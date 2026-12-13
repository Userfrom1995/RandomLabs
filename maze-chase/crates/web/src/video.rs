//! Canvas framebuffer for the browser harness: game state to RGBA pixels.
//!
//! This module mirrors `maze_chase_terminal::raster` pixel-for-pixel at the
//! board level (fixed [`BOARD_PPT`], same iteration order, same animation
//! cadence) but packs pixels as RGBA bytes for `<canvas>` via `putImageData`.
//! It is read-only over the engine: no gameplay logic lives here, only the
//! mapping from `Game` state to pixels.
//!
//! Layout: the board is [`BOARD_W`]x[`BOARD_H`] pixels. The JS harness scales
//! it with [`fit_canvas`] / [`blit_scaled`], which shrink the whole board
//! onto canvases smaller than the board instead of clipping it.
//!
//! Glyph legend (see `maze_chase_assets::sprites`): `.` transparent,
//! `#` outline, `o` body fill (actor color), `*` highlight. Alpha is always
//! 255 (fully opaque).

use maze_chase_assets::anim;
use maze_chase_assets::sprites;
use maze_chase_assets::themes::{mix, Rgb, Theme};
use maze_chase_engine::actors::Dir;
use maze_chase_engine::game::{Game, GameState};
use maze_chase_engine::ghosts::WardenState;
use maze_chase_engine::maze::{Tile, HEIGHT, WIDTH};
use maze_chase_engine::tuning;

/// Pixels per tile for the web board (matches the terminal default tier).
pub const BOARD_PPT: u32 = 8;
/// Board width in pixels: 28 tiles * 8.
pub const BOARD_W: u32 = 224;
/// Board height in pixels: 31 tiles * 8.
pub const BOARD_H: u32 = 248;

/// An RGBA frame, row-major, `w`x`h` pixels, `px.len() == w*h*4`.
#[derive(Clone, PartialEq, Eq, Debug)]
pub struct Frame {
    pub w: u32,
    pub h: u32,
    pub px: Vec<u8>,
}

impl Frame {
    /// Blank frame filled with `bg` (alpha 255 everywhere).
    pub fn blank(w: u32, h: u32, bg: Rgb) -> Self {
        let n = (w as u64).saturating_mul(h as u64).saturating_mul(4) as usize;
        let mut px = Vec::with_capacity(n);
        let cell = [bg.0, bg.1, bg.2, 255];
        for _ in 0..n / 4 {
            px.extend_from_slice(&cell);
        }
        Self { w, h, px }
    }

    /// Pixel at `(x, y)` as `(r, g, b, a)`, or `None` when out of bounds.
    pub fn get(&self, x: i32, y: i32) -> Option<(u8, u8, u8, u8)> {
        if x < 0 || y < 0 || x >= self.w as i32 || y >= self.h as i32 {
            return None;
        }
        let i = ((y as u64 * self.w as u64 + x as u64) * 4) as usize;
        if i + 4 > self.px.len() {
            return None;
        }
        Some((self.px[i], self.px[i + 1], self.px[i + 2], self.px[i + 3]))
    }

    /// Paint `c` at `(x, y)` (alpha 255); silently clips out of bounds.
    pub fn set(&mut self, x: i32, y: i32, c: Rgb) {
        if x < 0 || y < 0 || x >= self.w as i32 || y >= self.h as i32 {
            return;
        }
        let i = ((y as u64 * self.w as u64 + x as u64) * 4) as usize;
        if i + 4 > self.px.len() {
            return;
        }
        self.px[i] = c.0;
        self.px[i + 1] = c.1;
        self.px[i + 2] = c.2;
        self.px[i + 3] = 255;
    }

    /// Count pixels exactly equal to `c` (RGB match, alpha ignored).
    pub fn count(&self, c: Rgb) -> usize {
        let (cells, _) = self.px.as_chunks::<4>();
        cells
            .iter()
            .filter(|p| p[0] == c.0 && p[1] == c.1 && p[2] == c.2)
            .count()
    }
}

/// Paint one legend glyph centered at pixel `(cx, cy)`.
fn paint_glyph(
    frame: &mut Frame,
    rows: &[&str],
    cx: i32,
    cy: i32,
    body: Rgb,
    outline: Rgb,
    highlight: Rgb,
) {
    let h = rows.len() as i32;
    let w = rows.first().map_or(0, |r| r.len()) as i32;
    for (gy, row) in rows.iter().enumerate() {
        for (gx, ch) in row.bytes().enumerate() {
            let c = match ch {
                b'.' => continue,
                b'#' => outline,
                b'o' => body,
                b'*' => highlight,
                _ => continue,
            };
            frame.set(cx - w / 2 + gx as i32, cy - h / 2 + gy as i32, c);
        }
    }
}

/// Engine heading mapped onto the shared authored-sheet selector.
fn facing_of(dir: Dir) -> sprites::Facing {
    match dir {
        Dir::Right => sprites::Facing::Right,
        Dir::Left => sprites::Facing::Left,
        Dir::Up => sprites::Facing::Up,
        Dir::Down => sprites::Facing::Down,
    }
}

/// Eye-bubble rung: the 5x5 pair at the low/default board, the authored
/// 7x7 pair once the tile grid is large enough to carry the trail.
fn eye_rung(ppt: i32) -> u8 {
    if ppt <= 8 {
        5
    } else {
        7
    }
}

/// Relish icon tier for a level: pairs of levels share one of six icons.
fn relish_icon_index(level: u32) -> usize {
    ((level.saturating_sub(1) / 2) as usize).min(5)
}

/// Render the full board frame: maze, pickups, relish, wardens, Pip.
///
/// Animation samples the engine clock, so the cadence is independent of
/// the display refresh rate and freezes with the simulation. `flash`
/// enables the fright-warning blink; accessibility callers pass `false` to
/// hold the hollow warning mask (honors reduced-flash).
pub fn render_board(game: &Game, theme: &Theme, flash: bool) -> Frame {
    render_board_with(game, theme, anim::Fx::new(flash, false))
}

/// Render with the full accessibility/staging option set (shared with the
/// terminal rasterizer): reduced flash/motion plus the title and pause
/// playfield dim while actors stay exempt on the pause hub.
pub fn render_board_with(game: &Game, theme: &Theme, opts: anim::Fx) -> Frame {
    const PPT: i32 = BOARD_PPT as i32;
    let flash = opts.flash && !opts.reduced_motion;
    let dim_p = |c: Rgb| -> Rgb {
        if opts.dim_playfield > 0.0 {
            mix(theme.bg, c, 1.0 - opts.dim_playfield)
        } else {
            c
        }
    };
    let dim_a = |c: Rgb| -> Rgb {
        if opts.dim_actors > 0.0 {
            mix(theme.bg, c, 1.0 - opts.dim_actors)
        } else {
            c
        }
    };
    let mut frame = Frame::blank(BOARD_W, BOARD_H, theme.bg);
    let crumb_field = game.maze.dot_bytes();
    let stride = (WIDTH * HEIGHT) as usize;

    for ty in 0..HEIGHT {
        for tx in 0..WIDTH {
            let x0 = tx * PPT;
            let y0 = ty * PPT;
            match game.maze.tile(tx, ty) {
                Tile::Wall => {
                    // Beveled wall: inner fill in the deep tone, inset
                    // face in the wall tone (margin max(8/4,1) = 2).
                    for py in y0..y0 + PPT {
                        for px in x0..x0 + PPT {
                            frame.set(px, py, dim_p(theme.wall_inner));
                        }
                    }
                    let m = (PPT / 4).max(1);
                    for py in y0 + m..y0 + PPT - m {
                        for px in x0 + m..x0 + PPT - m {
                            frame.set(px, py, dim_p(theme.wall));
                        }
                    }
                }
                Tile::Door => {
                    let mid = y0 + PPT / 2;
                    for px in x0..x0 + PPT {
                        frame.set(px, mid, dim_p(theme.accent));
                        frame.set(px, mid - 1, dim_p(theme.accent));
                    }
                }
                Tile::House => {}
                Tile::Dot | Tile::Energizer | Tile::Plain => {
                    let i = (ty * WIDTH + tx) as usize;
                    if crumb_field.get(i).copied().unwrap_or(0) == 1 {
                        paint_glyph(
                            &mut frame,
                            &sprites::CRUMB,
                            x0 + PPT / 2,
                            y0 + PPT / 2,
                            dim_p(theme.crumb),
                            dim_p(theme.text),
                            dim_p(theme.eyes),
                        );
                    }
                    if crumb_field.get(stride + i).copied().unwrap_or(0) == 1 {
                        let glyph: &[&str] = if !opts.reduced_motion
                            && flash
                            && anim::sunseed_halo(game.elapsed())
                        {
                            &sprites::SUNSEED_B
                        } else {
                            &sprites::SUNSEED_A
                        };
                        paint_glyph(
                            &mut frame,
                            glyph,
                            x0 + PPT / 2,
                            y0 + PPT / 2,
                            dim_p(theme.sunseed),
                            dim_p(theme.sunseed),
                            dim_p(theme.eyes),
                        );
                    }
                }
            }
        }
    }

    // Bonus relish on its tile while it waits.
    if game.relish.active {
        let (rtx, rty) = tuning::RELISH_TILE;
        let rung = if PPT >= 21 { 11 } else { 7 };
        let icon: &[&str] = sprites::relish_icon(relish_icon_index(game.level), rung);
        let bob = if opts.reduced_motion {
            0
        } else {
            anim::relish_bob(game.elapsed())
        };
        paint_glyph(
            &mut frame,
            icon,
            rtx * PPT + PPT / 2,
            rty * PPT + PPT / 2 + bob,
            dim_p(theme.accent),
            dim_p(theme.text),
            dim_p(theme.eyes),
        );
    }

    // Wardens under Pip (Pip paints last).
    let fright = game.wardens.fright_active();
    let fright_elapsed = game.wardens.fright_total - game.wardens.fright_t;
    let flash_t_left = if flash {
        game.wardens.fright_t
    } else {
        f32::INFINITY
    };
    let bodies = [
        dim_a(theme.bram),
        dim_a(theme.kessa),
        dim_a(theme.jory),
        dim_a(theme.nib),
    ];
    let eye_color = dim_a(theme.eyes);
    let fright_color = dim_a(theme.fright);
    let text_color = dim_a(theme.text);
    for warden in game.wardens.wardens.iter() {
        let cx = (warden.actor.x * PPT as f32) as i32;
        let cy = (warden.actor.y * PPT as f32) as i32;
        match warden.state {
            WardenState::Eyes => {
                let eye_rows = sprites::eyes_rows_for(facing_of(warden.actor.dir), eye_rung(PPT));
                let eyes: Vec<&str> = eye_rows.iter().map(|s| s.as_str()).collect();
                paint_glyph(&mut frame, &eyes, cx, cy, eye_color, eye_color, eye_color);
            }
            _ => {
                let body_glyph: &[&str] = match warden.index {
                    0 => &sprites::WARDEN_BRAM,
                    1 => &sprites::WARDEN_KESSA,
                    2 => &sprites::WARDEN_JORY,
                    _ => &sprites::WARDEN_NIB,
                };
                if fright && warden.state == WardenState::Active {
                    let mask: &[&str] = match anim::fright_mask_id(fright_elapsed, flash_t_left) {
                        "fright_entry" => &sprites::FRIGHT_MASK_ENTRY,
                        "fright_mask_flash" => &sprites::FRIGHT_MASK_FLASH,
                        _ => &sprites::FRIGHT_MASK,
                    };
                    paint_glyph(
                        &mut frame,
                        mask,
                        cx,
                        cy,
                        fright_color,
                        text_color,
                        eye_color,
                    );
                    let eye_rows =
                        sprites::eyes_rows_for(facing_of(warden.actor.dir), eye_rung(PPT));
                    let eyes: Vec<&str> = eye_rows.iter().map(|s| s.as_str()).collect();
                    paint_glyph(&mut frame, &eyes, cx, cy, eye_color, eye_color, eye_color);
                } else {
                    let body = bodies.get(warden.index).copied().unwrap_or(bodies[0]);
                    paint_glyph(&mut frame, body_glyph, cx, cy, body, text_color, eye_color);
                    let eye_rows =
                        sprites::eyes_rows_for(facing_of(warden.actor.dir), eye_rung(PPT));
                    let eyes: Vec<&str> = eye_rows.iter().map(|s| s.as_str()).collect();
                    // Eye overlay sits high on the 11-tall body.
                    paint_glyph(
                        &mut frame,
                        &eyes,
                        cx,
                        cy - 1,
                        eye_color,
                        eye_color,
                        eye_color,
                    );
                }
            }
        }
    }

    // Pip paints last (death clip while dying, chomp cycle in play).
    let (pcx, pcy) = (
        (game.player.x * PPT as f32) as i32,
        (game.player.y * PPT as f32) as i32,
    );
    if game.state == GameState::Dying {
        let clip: &[&str] = sprites::PIP_DEATH
            [anim::death_frame_for(game.state_elapsed(), opts.reduced_motion || !flash)];
        paint_glyph(
            &mut frame,
            clip,
            pcx,
            pcy,
            dim_a(theme.pip),
            dim_a(theme.text),
            eye_color,
        );
    } else {
        let phase = if opts.reduced_motion {
            0
        } else {
            game.fx.chomp_phase()
        };
        let rows = sprites::pip_facing_rows(phase, facing_of(game.player.dir), 11);
        let refs: Vec<&str> = rows.iter().map(|s| s.as_str()).collect();
        let hop = if opts.reduced_motion {
            0
        } else {
            game.fx.hop_frame().map(sprites::hop_offset).unwrap_or(0)
        };
        paint_glyph(
            &mut frame,
            &refs,
            pcx,
            pcy + hop,
            dim_a(theme.pip),
            dim_a(theme.text),
            eye_color,
        );
    }

    // Pickup ripple above Pip, so the player never hides it.
    if !opts.reduced_motion && flash {
        if let Some((anchor, idx)) = game.fx.pickup_burst() {
            paint_glyph(
                &mut frame,
                &sprites::PICKUP_BURST[idx],
                (anchor.x * PPT as f32) as i32,
                (anchor.y * PPT as f32) as i32,
                dim_p(theme.accent),
                dim_p(theme.text),
                dim_p(theme.eyes),
            );
        }
    }

    // Committed-turn spark above Pip, then the spare-wick bloom.
    if !opts.reduced_motion {
        if let Some(anchor) = game.fx.turn_spark() {
            paint_glyph(
                &mut frame,
                &sprites::TURN_SPARK,
                (anchor.x * PPT as f32) as i32,
                (anchor.y * PPT as f32) as i32,
                dim_p(theme.text),
                dim_p(theme.text),
                dim_p(theme.text),
            );
        }
    }
    if let Some(idx) = game.fx.lily_frame() {
        let idx = if opts.reduced_motion || !flash {
            0
        } else {
            idx
        };
        paint_glyph(
            &mut frame,
            &sprites::GOLDEN_LILY[idx],
            (BOARD_W / 2) as i32,
            (BOARD_H / 2) as i32,
            dim_p(theme.accent),
            dim_p(theme.text),
            dim_p(theme.eyes),
        );
    }

    // Lantern sweep after the actors, then the lily-crown banner, exactly
    // like the shared raster.
    if game.state == GameState::Clearing {
        let elapsed = game.state_elapsed();
        if !opts.reduced_motion && flash {
            if let Some(p) = anim::level_clear_sweep(elapsed) {
                let band = (PPT * 2) as u32;
                let x = (p * frame.w as f32) as u32;
                let tint = mix(theme.bg, dim_p(theme.accent), 0.45);
                for bx in x..(x + band).min(frame.w) {
                    for y in 0..frame.h as i32 {
                        frame.set(bx as i32, y, tint);
                    }
                }
            }
        }
        let banner = if opts.reduced_motion || !flash {
            elapsed.is_finite() && (0.0..1.2).contains(&elapsed)
        } else {
            anim::level_clear_banner_on(elapsed)
        };
        if banner {
            paint_glyph(
                &mut frame,
                &sprites::LILY_CROWN,
                (BOARD_W / 2) as i32,
                (BOARD_H / 2) as i32,
                dim_p(theme.accent),
                dim_p(theme.text),
                dim_p(theme.eyes),
            );
        }
    }

    // Rising score floaters on an opaque plate (desktop and web only).
    paint_floaters(&mut frame, game, theme, opts.reduced_motion);

    frame
}

/// Rising score floaters, stripped under reduced motion (desktop and web).
fn paint_floaters(frame: &mut Frame, game: &Game, theme: &Theme, reduced_motion: bool) {
    if reduced_motion {
        return;
    }
    for (floater, progress) in game.fx.floaters() {
        paint_floater(frame, &floater, progress, theme);
    }
}

/// One floater: 5x7 numerals rising 8 px over 500 ms on an opaque plate.
fn paint_floater(
    frame: &mut Frame,
    floater: &maze_chase_engine::effects::Floater,
    progress: f32,
    theme: &Theme,
) {
    const PPT: i32 = BOARD_PPT as i32;
    let text = floater.points.to_string();
    let rise = (progress * 8.0) as i32;
    let cx = (floater.x * PPT as f32) as i32;
    let cy = (floater.y * PPT as f32) as i32 - rise;
    let w = text.chars().count() as i32 * 6 - 1;
    let x0 = (cx - w / 2).clamp(1, frame.w as i32 - w - 2);
    let y0 = (cy - 3).clamp(9, frame.h as i32 - 10);
    for y in y0 - 1..y0 + 8 {
        for x in x0 - 1..x0 + w + 1 {
            frame.set(x, y, theme.bg);
        }
    }
    for (i, ch) in text.chars().enumerate() {
        let digit = ch.to_digit(10).unwrap_or(0) as usize;
        let glyph = &sprites::DIGITS[digit];
        let x = x0 + i as i32 * 6;
        for (gy, row) in glyph.iter().enumerate() {
            for (gx, ink) in row.bytes().enumerate() {
                if ink == b'#' {
                    frame.set(x + gx as i32, y0 + gy as i32, theme.text);
                }
            }
        }
    }
}

/// Fractional fit of the board inside a canvas: the drawn size that
/// preserves the board aspect at the largest scale the canvas allows,
/// plus the letterbox offset. Scales below 1 shrink the whole board onto
/// small canvases instead of clipping a native-size board, so every
/// canvas shows the complete maze.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct Fit {
    pub dw: u32,
    pub dh: u32,
    pub ox: u32,
    pub oy: u32,
}

/// Fit the [`BOARD_W`]x[`BOARD_H`] board into a `canvas_w`x`canvas_h` canvas.
///
/// The scale is the fractional `min(canvas_w/224, canvas_h/248)`; the drawn
/// size rounds to whole pixels and never exceeds the canvas. A zero canvas
/// in either dimension returns zero sizes and offsets (no division by
/// zero, no panic).
pub fn fit_canvas(canvas_w: u32, canvas_h: u32) -> Fit {
    if canvas_w == 0 || canvas_h == 0 {
        return Fit {
            dw: 0,
            dh: 0,
            ox: 0,
            oy: 0,
        };
    }
    let scale =
        (canvas_w as f32 / BOARD_W as f32).min(canvas_h as f32 / BOARD_H as f32);
    let dw = ((BOARD_W as f32 * scale).round() as u32)
        .max(1)
        .min(canvas_w);
    let dh = ((BOARD_H as f32 * scale).round() as u32)
        .max(1)
        .min(canvas_h);
    Fit {
        dw,
        dh,
        ox: (canvas_w - dw) / 2,
        oy: (canvas_h - dh) / 2,
    }
}

/// Blit `src` onto `dst` (a `dw`x`dh` RGBA canvas, `dw*dh*4` bytes).
///
/// Fills `dst` with `bg`, then nearest-neighbor maps the `fit` rectangle
/// onto the source at offset (`fit.ox`, `fit.oy`), clipping to the
/// `dw`x`dh` bounds. Fractional scales replicate some source pixels and
/// skip none when enlarging, and skip some when shrinking, so the whole
/// board always lands inside the canvas. Never panics: short buffers
/// simply paint the bytes that fit.
pub fn blit_scaled(dst: &mut [u8], dw: u32, dh: u32, src: &Frame, fit: &Fit, bg: Rgb) {
    let cell = [bg.0, bg.1, bg.2, 255];
    // Fill the whole buffer with the background (any trailing partial cell,
    // when the buffer is not a multiple of 4, is padded opaque).
    let (cells, tail) = dst.as_chunks_mut::<4>();
    for chunk in cells {
        *chunk = cell;
    }
    for b in tail {
        *b = 255;
    }
    if fit.dw == 0 || fit.dh == 0 || src.w == 0 || src.h == 0 || dw == 0 || dh == 0 {
        return;
    }
    // Fixed-point nearest-neighbor stepping (1/65536 source-pixel units):
    // each destination pixel advances the source coordinate by
    // src_size/dest_size, with no division inside the loops.
    let step_x = ((src.w as u64) << 16) / fit.dw as u64;
    let step_y = ((src.h as u64) << 16) / fit.dh as u64;
    let mut acc_y: u64 = 0;
    for dy in 0..fit.dh {
        let y = fit.oy as u64 + dy as u64;
        if y >= dh as u64 {
            break;
        }
        let sy = ((acc_y >> 16) as u32).min(src.h - 1) as u64;
        acc_y += step_y;
        let mut acc_x: u64 = 0;
        for dx in 0..fit.dw {
            let x = fit.ox as u64 + dx as u64;
            if x >= dw as u64 {
                break;
            }
            let sx = ((acc_x >> 16) as u32).min(src.w - 1) as u64;
            acc_x += step_x;
            let si = ((sy * src.w as u64 + sx) * 4) as usize;
            if si + 4 > src.px.len() {
                continue;
            }
            let di = ((y * dw as u64 + x) * 4) as usize;
            if di + 4 <= dst.len() {
                dst[di..di + 4].copy_from_slice(&src.px[si..si + 4]);
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use maze_chase_assets::themes;

    fn fresh() -> Game {
        Game::new(7, 1)
    }

    #[test]
    fn board_dimensions_exact() {
        let g = fresh();
        let f = render_board(&g, &themes::DUSK_POND, true);
        assert_eq!((f.w, f.h), (BOARD_W, BOARD_H));
        assert_eq!((f.w, f.h), (224, 248));
        assert_eq!(f.px.len(), 224 * 248 * 4);
    }

    #[test]
    fn walls_and_crumbs_painted() {
        let g = fresh();
        let f = render_board(&g, &themes::DUSK_POND, true);
        assert!(f.count(themes::DUSK_POND.wall) > 100);
        assert!(f.count(themes::DUSK_POND.wall_inner) > 100);
        assert!(f.count(themes::DUSK_POND.crumb) > 200);
    }

    #[test]
    fn sunseed_animates() {
        let mut g = fresh();
        let a = render_board(&g, &themes::DUSK_POND, true);
        g.tick_count = 24; // 0.2 s on the engine clock
        let b = render_board(&g, &themes::DUSK_POND, true);
        assert_ne!(a.px, b.px, "sunseed halo must animate");
    }

    #[test]
    fn animation_samples_the_engine_clock() {
        let theme = themes::DUSK_POND;
        let g = fresh();
        let a = render_board(&g, &theme, true);
        assert_eq!(a, render_board(&g, &theme, true), "same clock, same pixels");

        // Sunseed halo flips 200 ms into the 400 ms cycle.
        let mut sun = fresh();
        let before = render_board(&sun, &theme, true);
        sun.tick_count = 24;
        assert_ne!(before.px, render_board(&sun, &theme, true).px);

        // Relish bob rides the shared 4 s engine phase.
        let mut relish = fresh();
        relish.relish.active = true;
        let bob0 = render_board(&relish, &theme, true);
        relish.tick_count = 60; // 0.5 s -> +1
        assert_ne!(bob0.px, render_board(&relish, &theme, true).px);

        // Idle Rill holds the open mouth across engine time.
        let mut idle = fresh();
        let mouth0 = render_board(&idle, &theme, true);
        idle.tick_count = 720;
        assert_eq!(mouth0, render_board(&idle, &theme, true));

        // Moving Rill chomps at 12 fps off the same clock.
        let mut moving = fresh();
        moving.fx.set_moving(true);
        let phase0 = render_board(&moving, &theme, true);
        moving.fx.advance(1.0 / 12.0);
        assert_ne!(phase0.px, render_board(&moving, &theme, true).px);
        moving.fx.set_moving(false);
        assert_eq!(
            mouth0.px,
            render_board(&moving, &theme, true).px,
            "stopping returns Rill to the open mouth"
        );
    }

    #[test]
    fn pip_and_wardens_painted_and_deterministic() {
        let g = fresh();
        let f = render_board(&g, &themes::DUSK_POND, true);
        assert!(f.count(themes::DUSK_POND.pip) > 10);
        assert!(f.count(themes::DUSK_POND.bram) > 5);
        assert!(f.count(themes::DUSK_POND.kessa) > 5);
        let again = render_board(&g, &themes::DUSK_POND, true);
        assert_eq!(f, again);
    }

    #[test]
    fn fright_masks_replace_active_bodies() {
        let g = fresh();
        let plain = render_board(&g, &themes::DUSK_POND, true);
        assert!(plain.count(themes::DUSK_POND.bram) > 5);
        // The mask glyph carries no body fill (`o`): Bram's hunt colors
        // vanish under the pale mask while housed wardens keep theirs.
        let mut g = fresh();
        g.wardens.start_fright(6.0);
        let f = render_board(&g, &themes::DUSK_POND, true);
        assert_eq!(f.count(themes::DUSK_POND.bram), 0);
        assert!(f.count(themes::DUSK_POND.kessa) > 5);
    }

    #[test]
    fn all_facings_render_pip() {
        for dir in [Dir::Right, Dir::Left, Dir::Up, Dir::Down] {
            let mut g = fresh();
            g.player.dir = dir;
            let f = render_board(&g, &themes::DUSK_POND, true);
            assert!(f.count(themes::DUSK_POND.pip) > 10, "{dir:?}");
        }
    }

    #[test]
    fn effects_and_death_follow_the_shared_clocks() {
        let theme = themes::DUSK_POND;
        let mut g = fresh();
        let base = render_board(&g, &theme, true);
        g.fx.pickup(g.player.x, g.player.y);
        let burst = render_board(&g, &theme, true);
        assert_ne!(burst.px, base.px);
        let (px, py) = (
            (g.player.x * BOARD_PPT as f32) as i32,
            (g.player.y * BOARD_PPT as f32) as i32,
        );
        assert_eq!(
            burst.get(px, py).map(|(r, g, b, _)| (r, g, b)),
            Some((theme.text.0, theme.text.1, theme.text.2)),
            "the burst must paint over Pip, not under the sprite"
        );
        g.fx.advance(0.3);
        assert_eq!(render_board(&g, &theme, true).px, base.px);

        g.fx.turn(g.player.x, g.player.y);
        assert_ne!(render_board(&g, &theme, true).px, base.px);
        g.fx.advance(0.2);
        g.fx.spare_wick();
        assert_ne!(render_board(&g, &theme, true).px, base.px);
        g.fx.advance(0.6);
        assert_eq!(render_board(&g, &theme, true).px, base.px);

        // Death: 100 ms frames from the state clock, then hold frame 3.
        let mut g = fresh();
        g.kill_player();
        for _ in 0..60 {
            g.tick(1.0 / 120.0);
        }
        let held = render_board(&g, &theme, true);
        // 0.5 s + 0.4 s lands on the same sunseed-halo phase.
        for _ in 0..48 {
            g.tick(1.0 / 120.0);
        }
        assert_eq!(render_board(&g, &theme, true), held);
    }

    #[test]
    fn reduced_motion_strips_score_floaters() {
        let theme = themes::DUSK_POND;
        let mut g = fresh();
        g.fx.score(100, g.player.x, g.player.y);
        assert_eq!(
            g.fx.floaters().count(),
            1,
            "the fixture needs a live floater"
        );
        let default_baseline = render_board_with(&fresh(), &theme, anim::Fx::new(true, false));
        let default = render_board_with(&g, &theme, anim::Fx::new(true, false));
        assert_ne!(
            default.px, default_baseline.px,
            "a live floater must paint under default motion"
        );
        let reduced_baseline = render_board_with(&fresh(), &theme, anim::Fx::new(true, true));
        let reduced = render_board_with(&g, &theme, anim::Fx::new(true, true));
        assert_eq!(
            reduced.px, reduced_baseline.px,
            "reduced motion must strip the floater instead of animating it"
        );
    }

    #[test]
    fn death_frame_boundaries_are_exact() {
        let theme = themes::DUSK_POND;
        let mut frames = Vec::new();
        for t in [0.0f32, 0.05, 0.1, 0.2, 0.4] {
            let mut g = fresh();
            g.kill_player();
            if t > 0.0 {
                g.tick(t);
            }
            frames.push(render_board(&g, &theme, true).px);
        }
        assert_eq!(frames[0], frames[1], "0.0 and 0.05 hold frame 0");
        assert_ne!(frames[1], frames[2], "0.1 starts frame 1");
        assert_ne!(frames[2], frames[3], "0.2 starts frame 2");
        assert_ne!(frames[3], frames[4], "0.4 holds the final frame");
        assert_ne!(frames[0], frames[4], "the first and last frames differ");
    }

    #[test]
    fn left_facing_warden_eyes_are_mirrored() {
        let theme = themes::DUSK_POND;
        let mut g = fresh();
        for warden in g.wardens.wardens.iter_mut() {
            warden.state = WardenState::Active;
        }
        // A wall corner keeps the 7x7 eye window free of pickups and Pip,
        // and Kessa carries no body highlight in the eyes color, so every
        // sampled eye pixel comes from the direction overlay itself.
        g.wardens.wardens[0].index = 1;
        g.wardens.wardens[0].actor.x = 0.5;
        g.wardens.wardens[0].actor.y = 0.5;
        g.wardens.fright_t = 0.0;
        let cx = (g.wardens.wardens[0].actor.x * BOARD_PPT as f32) as i32;
        let cy = (g.wardens.wardens[0].actor.y * BOARD_PPT as f32) as i32 - 1;
        let eye_positions = |frame: &Frame| {
            let mut set = std::collections::BTreeSet::new();
            for dy in -3..=3 {
                for dx in -3..=3 {
                    if frame.get(cx + dx, cy + dy).map(|(r, g, b, _)| (r, g, b))
                        == Some((theme.eyes.0, theme.eyes.1, theme.eyes.2))
                    {
                        set.insert((dx, dy));
                    }
                }
            }
            set
        };
        g.wardens.wardens[0].actor.dir = Dir::Left;
        let left = eye_positions(&render_board(&g, &theme, true));
        g.wardens.wardens[0].actor.dir = Dir::Right;
        let right = eye_positions(&render_board(&g, &theme, true));
        assert!(
            !right.is_empty(),
            "the right-facing eye pixels must be found"
        );
        let mirror: std::collections::BTreeSet<_> =
            right.iter().map(|&(dx, dy)| (-dx, dy)).collect();
        assert_ne!(
            left, right,
            "left-facing eyes must differ from right-facing eyes"
        );
        assert_eq!(left, mirror, "left eyes must be the horizontal mirror");
    }

    #[test]
    fn up_and_down_use_authored_sheets() {
        let theme = themes::DUSK_POND;
        let mut g = fresh();
        g.player.dir = Dir::Up;
        let up = render_board(&g, &theme, true);
        g.player.dir = Dir::Down;
        let down = render_board(&g, &theme, true);
        assert_ne!(up.px, down.px);
    }

    #[test]
    fn level_clear_sweep_paints_after_the_actors() {
        let theme = themes::DUSK_POND;
        let mut g = fresh();
        g.state = GameState::Clearing;
        for _ in 0..18 {
            g.tick(1.0 / 120.0);
        }
        let f = render_board(&g, &theme, true);
        let p = anim::level_clear_sweep(g.state_elapsed()).expect("sweep window");
        let x = (p * f.w as f32) as i32;
        let tint = mix(theme.bg, theme.accent, 0.45);
        assert_eq!(f.get(x + 1, 0), Some((tint.0, tint.1, tint.2, 255)));
        assert_eq!(f.get(x + 1, 1), Some((tint.0, tint.1, tint.2, 255)));
    }

    #[test]
    fn fit_math() {
        assert_eq!(
            fit_canvas(224, 248),
            Fit {
                dw: 224,
                dh: 248,
                ox: 0,
                oy: 0
            }
        );
        assert_eq!(
            fit_canvas(448, 496),
            Fit {
                dw: 448,
                dh: 496,
                ox: 0,
                oy: 0
            }
        );
        // Fractional scale fills the limiting dimension (600 px tall here)
        // instead of dropping to the next whole-pixel scale.
        assert_eq!(
            fit_canvas(800, 600),
            Fit {
                dw: 542,
                dh: 600,
                ox: 129,
                oy: 0
            }
        );
        // Smaller than the board: the whole board shrinks to fit.
        let small = fit_canvas(100, 100);
        assert_eq!((small.dw, small.dh), (90, 100));
        assert_eq!((small.ox, small.oy), (5, 0));
        // A 1x1 canvas still gets a 1x1 drawn board.
        assert_eq!(
            fit_canvas(1, 1),
            Fit {
                dw: 1,
                dh: 1,
                ox: 0,
                oy: 0
            }
        );
        // Zero canvas: no panic, no divide by zero.
        assert_eq!(
            fit_canvas(0, 0),
            Fit {
                dw: 0,
                dh: 0,
                ox: 0,
                oy: 0
            }
        );
        assert_eq!(
            fit_canvas(0, 600),
            Fit {
                dw: 0,
                dh: 0,
                ox: 0,
                oy: 0
            }
        );
        assert_eq!(
            fit_canvas(800, 0),
            Fit {
                dw: 0,
                dh: 0,
                ox: 0,
                oy: 0
            }
        );
        // The drawn board never exceeds the canvas and keeps its aspect
        // (within rounding) at phone-like backing sizes.
        for (w, h) in [(716, 792), (358, 396), (1920, 1080), (333, 777)] {
            let fit = fit_canvas(w, h);
            assert!(fit.dw >= 1 && fit.dw <= w, "{w}x{h}: {fit:?}");
            assert!(fit.dh >= 1 && fit.dh <= h, "{w}x{h}: {fit:?}");
            assert_eq!(fit.ox, (w - fit.dw) / 2, "{w}x{h}: {fit:?}");
            assert_eq!(fit.oy, (h - fit.dh) / 2, "{w}x{h}: {fit:?}");
            let aspect_err =
                (fit.dw as f32 / BOARD_W as f32 - fit.dh as f32 / BOARD_H as f32).abs();
            assert!(aspect_err < 0.02, "{w}x{h}: aspect err {aspect_err}");
        }
    }

    #[test]
    fn blit_round_trips_exact_size() {
        let mut src = Frame::blank(2, 2, Rgb(10, 20, 30));
        src.set(1, 0, Rgb(200, 0, 0));
        src.set(0, 1, Rgb(0, 200, 0));
        src.set(1, 1, Rgb(0, 0, 200));
        let fit = Fit {
            dw: 2,
            dh: 2,
            ox: 0,
            oy: 0,
        };
        let mut dst = vec![0u8; 2 * 2 * 4];
        blit_scaled(&mut dst, 2, 2, &src, &fit, Rgb(0, 0, 0));
        assert_eq!(dst, src.px);
    }

    #[test]
    fn blit_letterbox_keeps_bg_border() {
        let src = Frame::blank(2, 2, Rgb(200, 0, 0));
        let fit = Fit {
            dw: 2,
            dh: 2,
            ox: 2,
            oy: 2,
        };
        let mut dst = vec![0u8; 6 * 6 * 4];
        let bg = Rgb(1, 2, 3);
        blit_scaled(&mut dst, 6, 6, &src, &fit, bg);
        // Corner stays background.
        assert_eq!(&dst[0..4], &[1, 2, 3, 255]);
        // Center 2x2 carries the source red.
        let at = |x: usize, y: usize| dst[(y * 6 + x) * 4..(y * 6 + x) * 4 + 4].to_vec();
        assert_eq!(at(2, 2), vec![200, 0, 0, 255]);
        assert_eq!(at(3, 3), vec![200, 0, 0, 255]);
        // Far corner still background.
        assert_eq!(at(5, 5), vec![1, 2, 3, 255]);
    }

    #[test]
    fn blit_clip_case_paints_visible_region() {
        let src = Frame::blank(2, 2, Rgb(200, 0, 0));
        // Oversized fit rectangle (4x4) clipped onto a 2x2 canvas: must not
        // panic, and every later row still paints its clipped part.
        let fit = Fit {
            dw: 4,
            dh: 4,
            ox: 0,
            oy: 0,
        };
        let mut dst = vec![0u8; 2 * 2 * 4];
        blit_scaled(&mut dst, 2, 2, &src, &fit, Rgb(0, 0, 0));
        assert_eq!(dst.len(), 2 * 2 * 4);
        // Visible region carries source pixels.
        assert_eq!(&dst[0..4], &[200, 0, 0, 255]);
        assert_eq!(&dst[8..12], &[200, 0, 0, 255]);
    }

    #[test]
    fn blit_fractional_upscale_fills_the_fit() {
        // 2x2 source with four distinct pixels, drawn into a 3x3 fit
        // (1.5x): nearest neighbor maps dest columns 0,1,2 to source
        // columns 0,0,1 (and rows likewise), filling the whole rectangle.
        let mut src = Frame::blank(2, 2, Rgb(10, 0, 0));
        src.set(1, 0, Rgb(20, 0, 0));
        src.set(0, 1, Rgb(30, 0, 0));
        src.set(1, 1, Rgb(40, 0, 0));
        let fit = Fit {
            dw: 3,
            dh: 3,
            ox: 0,
            oy: 0,
        };
        let mut dst = vec![0u8; 3 * 3 * 4];
        blit_scaled(&mut dst, 3, 3, &src, &fit, Rgb(0, 0, 0));
        let at = |x: usize, y: usize| dst[(y * 3 + x) * 4];
        let row0: Vec<u8> = (0..3).map(|x| at(x, 0)).collect();
        let row2: Vec<u8> = (0..3).map(|x| at(x, 2)).collect();
        assert_eq!(row0, vec![10, 10, 20]);
        assert_eq!(row2, vec![30, 30, 40]);
    }

    #[test]
    fn blit_fractional_downscale_shows_whole_source() {
        // 4x4 source drawn into 2x2: dest pixels sample source pixels
        // (0,0), (2,0), (0,2), (2,2), so all four corners of the source
        // region appear instead of a clipped top-left quadrant.
        let mut src = Frame::blank(4, 4, Rgb(0, 0, 0));
        src.set(0, 0, Rgb(1, 0, 0));
        src.set(2, 0, Rgb(2, 0, 0));
        src.set(0, 2, Rgb(3, 0, 0));
        src.set(2, 2, Rgb(4, 0, 0));
        src.set(3, 3, Rgb(9, 0, 0));
        let fit = Fit {
            dw: 2,
            dh: 2,
            ox: 0,
            oy: 0,
        };
        let mut dst = vec![0u8; 2 * 2 * 4];
        blit_scaled(&mut dst, 2, 2, &src, &fit, Rgb(0, 0, 0));
        let reds: Vec<u8> = dst.chunks(4).map(|p| p[0]).collect();
        assert_eq!(reds, vec![1, 2, 3, 4]);
    }

    #[test]
    fn golden_determinism_across_theme_and_bg_pixel() {
        let g = fresh();
        let a = render_board(&g, &themes::MORNING_SHALLOWS, true);
        let b = render_board(&g, &themes::MORNING_SHALLOWS, true);
        assert_eq!(a, b);
        // Tile (13,13) is gatehouse interior: nothing paints over it.
        let (x, y) = (13 * BOARD_PPT as i32 + 4, 13 * BOARD_PPT as i32 + 4);
        let t = themes::MORNING_SHALLOWS;
        assert_eq!(
            a.get(x, y),
            Some((t.bg.0, t.bg.1, t.bg.2, 255)),
            "house tile center must be theme bg"
        );
    }

    #[test]
    fn frame_get_set_count_basics() {
        let mut f = Frame::blank(4, 4, Rgb(1, 2, 3));
        assert_eq!(f.px.len(), 4 * 4 * 4);
        assert_eq!(f.get(0, 0), Some((1, 2, 3, 255)));
        assert_eq!(f.get(-1, 0), None);
        assert_eq!(f.get(4, 0), None);
        f.set(1, 1, Rgb(9, 9, 9));
        assert_eq!(f.get(1, 1), Some((9, 9, 9, 255)));
        assert_eq!(f.count(Rgb(9, 9, 9)), 1);
        // Out-of-bounds writes are silent no-ops.
        f.set(-5, -5, Rgb(9, 9, 9));
        f.set(99, 99, Rgb(9, 9, 9));
        assert_eq!(f.count(Rgb(9, 9, 9)), 1);
    }
}
