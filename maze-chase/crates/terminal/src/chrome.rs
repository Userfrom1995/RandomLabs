//! Chrome text: HUD bars, side panel, and full-screen menus.
//!
//! All builders here return plain (uncolored) lines; the binary positions
//! and paints them. Pure and unit-tested: every surface the game shows
//! has its text pinned here, including the too-small card and the tier
//! trail that says exactly what degraded.

use crate::scores::Score;
use crate::screens::{MenuItem, PauseItem, TITLE_BANNER};
use maze_chase_assets::anim;
use maze_chase_config::settings::Settings;
use maze_chase_config::{Action, Keymap};
use maze_chase_engine::game::{Game, GameState};

/// Center `lines` in a `cols`x`rows` window (pads top and sides).
pub fn centered(lines: &[String], cols: usize, rows: usize) -> Vec<String> {
    let top = rows.saturating_sub(lines.len()) / 2;
    let mut out = vec![String::new(); top];
    for line in lines {
        let line = line.chars().take(cols).collect::<String>();
        let pad = cols.saturating_sub(line.chars().count()) / 2;
        out.push(format!("{}{}", " ".repeat(pad), line));
    }
    while out.len() < rows {
        out.push(String::new());
    }
    out.truncate(rows);
    out
}

/// Too-small card for windows below the minimum.
pub fn too_small_card(cols: u16, rows: u16, min_cols: u16, min_rows: u16) -> Vec<String> {
    centered(
        &[
            "MAZE CHASE".to_string(),
            format!("window {cols}x{rows} is too small"),
            format!("needs at least {min_cols}x{min_rows}"),
            "resize the window: the game re-fits live".to_string(),
        ],
        cols as usize,
        rows as usize,
    )
}

/// Seconds left in a running fright turn, in tenths: `fright_t`
/// clamped to the window that started it (`fright_total`, set together
/// with the timer by `start_fright`, so production always sets both
/// together). A non-finite or negative remaining time, or a window
/// length that is not positive and finite, reads as 0, and an
/// over-long timer reads as the full window, mirroring the desktop
/// helper.
fn fright_seconds(game: &Game) -> f32 {
    let total = game.wardens.fright_total;
    let cap = if total.is_finite() && total > 0.0 {
        total
    } else {
        0.0
    };
    let left = game.wardens.fright_t;
    if left.is_finite() && left > 0.0 {
        left.min(cap)
    } else {
        0.0
    }
}

/// Fright badge for the whole active window plus the final-tail meter.
///
/// The badge names the fright for as long as the window is active and
/// carries the seconds left in tenths after its label, so the early
/// turn shows its deadline instead of a static badge. The lowercase
/// `s` matches this panel's CLOCK and RELISH rows. The 30-segment
/// countdown joins only in the final 1.5 s, after the label and its
/// seconds, so the side panel wraps the meter beneath the labelled
/// line exactly as before, and the banner replaces the flashing
/// instruction for reduced-flash players (information, not
/// decoration). Segments differ by glyph as well as brightness so the
/// drain reads in grayscale.
pub fn fright_readout(game: &Game, reduced_flash: bool) -> Option<String> {
    if !game.wardens.fright_active() {
        return None;
    }
    if !game.wardens.fright_flashing() {
        return Some(format!("FRIGHT! {:.1}s", fright_seconds(game)));
    }
    let label = if reduced_flash {
        "THE TURN ENDS"
    } else {
        "FRIGHT"
    };
    Some(format!(
        "{label} {:.1}s {}",
        fright_seconds(game),
        fright_bar(game)
    ))
}

/// The 30-segment fright bar, filled from the left.
fn fright_bar(game: &Game) -> String {
    let lit = anim::fright_bar_segments(game.wardens.fright_t).min(30);
    (0..30).map(|i| if i < lit { '█' } else { '░' }).collect()
}

/// Fright lines for a panel that may be narrower than the 30 segments.
/// The label takes the first line; the segments wrap evenly beneath it.
pub fn fright_lines(game: &Game, reduced_flash: bool, width: usize) -> Vec<String> {
    let Some(readout) = fright_readout(game, reduced_flash) else {
        return Vec::new();
    };
    if readout.chars().count() <= width || width == 0 {
        return vec![readout];
    }
    let split = readout
        .chars()
        .position(|c| c == '█' || c == '░')
        .unwrap_or(readout.chars().count());
    let label: String = readout.chars().take(split).collect();
    let bar: Vec<char> = readout.chars().skip(split).collect();
    if bar.is_empty() {
        return vec![label.trim_end().to_string()];
    }
    let rows = bar.len().div_ceil(width);
    let chunk = bar.len().div_ceil(rows);
    let mut lines = vec![label.trim_end().to_string()];
    for c in bar.chunks(chunk) {
        lines.push(c.iter().collect());
    }
    lines
}

/// Dots completion bar glyph run: `width` cells, `cleared/total` filled.
fn dots_bar(game: &Game, width: usize) -> String {
    if width == 0 {
        return String::new();
    }
    let total = game.maze.total_pickups().max(1);
    let left = game.dots_left();
    let cleared = total.saturating_sub(left);
    let filled = (cleared * width).div_ceil(total).min(width);
    format!("{}{}", "█".repeat(filled), "░".repeat(width - filled))
}

/// Compact top HUD bar (narrow windows): three lines, each clipped to
/// `max_width` cells. Best moves to the pause hub so the compact rows can
/// carry score, wicks, level, the dots bar, and the fright/relish badges.
/// A timed clock displaced by the fright badge rides that badge row
/// instead whenever the band width allows.
pub fn top_bar(game: &Game, _best: u32, reduced_flash: bool, max_width: usize) -> [String; 3] {
    let state = match game.state {
        GameState::Play => "",
        GameState::Dying => "  OUCH",
        GameState::Clearing => "  CLEAR!",
        GameState::Over => "  GAME OVER",
    };
    let total = game.maze.total_pickups().max(1);
    let left = game.dots_left();
    let mut dots = format!("DOTS {} {}/{}", dots_bar(game, 30), left, total);
    if game.relish.active {
        // The counted badge goes in whole or not at all: when both the
        // value and the countdown do not fit, the value-only badge
        // (the old form) still shows, so adding the countdown can
        // never push the relish signal out of the band entirely. At
        // the 62x35 minimum (56 cells, worst tier, fresh 448/449
        // dots) the counted form measures exactly 56 cells.
        let counted = format!("  R+{} {:.1}s", game.relish.value, relish_seconds(game));
        let plain = format!("  R+{}", game.relish.value);
        if dots.chars().count() + counted.chars().count() <= max_width {
            dots.push_str(&counted);
        } else if dots.chars().count() + plain.chars().count() <= max_width {
            dots.push_str(&plain);
        }
    }
    let mode = game.mode.as_str().to_uppercase();
    let clock = mode_clock(game);
    let mode_line = if clock.is_empty() {
        format!("MODE {mode}")
    } else {
        format!("MODE {mode} {clock}")
    };
    let fright = fright_readout(game, reduced_flash).map(|readout| {
        // The fright badge takes the MODE row for the whole turn, so a
        // timed clock riding only that row would vanish exactly while
        // the player is hunting wardens (Time Attack sunseeds burn up
        // to 6 s of the 120 s limit). Append the same elapsed/budget
        // pair to the fright readout when the band has room: early
        // (`FRIGHT! 6.0s 42.3s / 120s`, 25 cells) and flashing
        // (label, seconds left, and bar plus pair: exactly 56 cells
        // at the worst realistic tail second and elapsed) both fit
        // the 56-cell minimum band. When only the fright form fits
        // (the reduced-flash flashing banner with its seconds is 49
        // cells, so the pair overflows the minimum band at every
        // elapsed), the readout shows alone exactly as before: the
        // clock never costs the player the fright signal or its
        // countdown.
        if clock.is_empty() {
            readout
        } else {
            let joined = format!("{readout} {clock}");
            if joined.chars().count() <= max_width {
                joined
            } else {
                readout
            }
        }
    });
    let lines = [
        format!(
            "SCORE {:06}  WICKS {}  LEVEL {:02}{}",
            game.score,
            game.lives.max(0),
            game.level,
            state
        ),
        dots,
        fright.unwrap_or(mode_line),
    ];
    lines.map(|line| line.chars().take(max_width).collect())
}

/// Side panel lines (wide windows, 26 columns).
pub fn side_panel(
    game: &Game,
    best: u32,
    tune: &str,
    tier: &str,
    reduced_flash: bool,
) -> Vec<String> {
    let mut lines = vec![
        "MAZE CHASE".to_string(),
        "".to_string(),
        format!("SCORE  {:06}", game.score),
        format!("BEST   {:06}", best.max(game.score)),
        format!("LIVES  {}", "●".repeat(game.lives.max(0) as usize)),
        format!("LEVEL  {:02}", game.level),
        format!("MODE   {}", game.mode.as_str()),
    ];
    let clock = mode_clock(game);
    if !clock.is_empty() {
        lines.push(format!("CLOCK  {clock}"));
    }
    let total = game.maze.total_pickups().max(1);
    lines.push(format!("DOTS   {}/{}", game.dots_left(), total));
    lines.push(dots_bar(game, 24));
    if let Some(relish) = relish_line(game) {
        lines.push(relish);
    }
    lines.extend(fright_lines(
        game,
        reduced_flash,
        crate::layout::SIDE_PANEL_COLS as usize,
    ));
    lines.push("".to_string());
    lines.push(format!("TUNE   {tune}"));
    lines.push(format!("VIDEO  {tier}"));
    lines.push("".to_string());
    lines.push("move: arrows/WASD".to_string());
    lines.push("P pause  M mute".to_string());
    lines.push("Esc menu".to_string());
    lines
}

/// Seconds left on a ripe relish, in tenths: the engine timer clamped
/// to the tuning-table expiry window (9.5 s). A non-finite or negative
/// timer reads as 0 and an over-long one as the full window, so a
/// hostile timer can never paint garbage, matching the desktop helper.
fn relish_seconds(game: &Game) -> f32 {
    use maze_chase_engine::tuning;
    if game.relish.timer.is_finite() && game.relish.timer > 0.0 {
        game.relish.timer.min(tuning::RELISH_EXPIRE_S)
    } else {
        0.0
    }
}

/// Ripe-relish side-panel line: the tier value plus the seconds left
/// before it fades, in tenths, on the existing RELISH row (no extra
/// row, so the panel height is unchanged). The `+` form matches the
/// compact badge, the browser badge, and the event ticker; the
/// lowercase `s` matches this panel's CLOCK row.
fn relish_line(game: &Game) -> Option<String> {
    if !game.relish.active {
        return None;
    }
    Some(format!(
        "RELISH +{} {:.1}s",
        game.relish.value,
        relish_seconds(game)
    ))
}

/// Timed-mode clock text: elapsed tenths against the mode budget from
/// the engine tuning table (the 120 s time-up limit, the 300 s sprint
/// par), matching the browser and desktop HUD clocks. Untimed modes
/// run no clock and return an empty string. A non-finite or negative
/// elapsed reads as 0, so a hostile `mode_t` can never paint garbage.
fn mode_clock(game: &Game) -> String {
    use maze_chase_engine::modes::GameMode;
    use maze_chase_engine::tuning;
    let limit = match game.mode {
        GameMode::TimeAttack => tuning::TIME_ATTACK_S,
        GameMode::Sprint => tuning::SPRINT_PAR_S,
        _ => return String::new(),
    };
    let elapsed = if game.mode_t.is_finite() && game.mode_t > 0.0 {
        game.mode_t
    } else {
        0.0
    };
    let limit_text = if limit.fract() == 0.0 {
        format!("{limit:.0}")
    } else {
        format!("{limit:.1}")
    };
    format!("{elapsed:.1}s / {limit_text}s")
}

/// Bottom hint line by surface.
pub fn hint(screen: &str, ticker: Option<&str>, tier_trail: Option<&str>) -> String {
    if let Some(trail) = tier_trail {
        return trail.to_string();
    }
    if let Some(t) = ticker {
        return t.to_string();
    }
    match screen {
        "playing" => "Arrows/WASD move · P pause · M mute · Esc menu".to_string(),
        "paused" => "Enter resume · Esc resume".to_string(),
        _ => "Enter select · Arrows move · Esc back".to_string(),
    }
}

/// Title screen lines.
pub fn title(
    selected: usize,
    scores_best: Option<u32>,
    tier: &str,
    trail: &[String],
) -> Vec<String> {
    let mut lines: Vec<String> = TITLE_BANNER.iter().map(|s| s.to_string()).collect();
    lines.push("".to_string());
    for (i, item) in MenuItem::ALL.iter().enumerate() {
        let cursor = if i == selected { "> " } else { "  " };
        lines.push(format!("{cursor}{}", item.label()));
    }
    let selected_item = MenuItem::ALL
        .get(selected)
        .copied()
        .unwrap_or(MenuItem::Play);
    lines.push(format!("  {}", selected_item.description()));
    lines.push("".to_string());
    if let Some(best) = scores_best {
        lines.push(format!("house best: {best:06}"));
    }
    lines.push(format!("video tier: {tier}"));
    for t in trail.iter().take(2) {
        lines.push(format!("degraded: {t}"));
    }
    lines.push("Bram heron · Kessa pike · Jory snake · Nib dragonfly".to_string());
    lines.push("clear 445 crumbs + 4 sunseeds; sunseeds turn the hunt".to_string());
    lines
}

/// Fixed chrome around the help body: title + blank header, blank +
/// hint footer.
const HELP_OVERHEAD: usize = 4;

/// Largest help scroll offset that keeps the body on screen in a
/// window of `rows` rows: body length minus the visible viewport, so
/// repeated Down can never scroll every help line away (evaluator
/// finding: the unclamped `help_scroll` scrolled the whole body off).
pub fn help_scroll_max(rows: usize) -> usize {
    let viewport = rows.saturating_sub(HELP_OVERHEAD).max(1);
    crate::screens::HELP_LINES.len().saturating_sub(viewport)
}

/// Help screen lines with the scroll offset clamped to the viewport.
pub fn help(scroll: usize, rows: usize) -> Vec<String> {
    let scroll = scroll.min(help_scroll_max(rows));
    let mut lines = vec!["HOW TO PLAY".to_string(), "".to_string()];
    lines.extend(
        crate::screens::HELP_LINES
            .iter()
            .skip(scroll)
            .map(|s| s.to_string()),
    );
    lines.push("".to_string());
    lines.push("Up/Down scroll · Esc back".to_string());
    lines
}

/// Scores screen lines.
pub fn scores_table(table: &[Score]) -> Vec<String> {
    let mut lines = vec!["HIGH SCORES (this machine)".to_string(), "".to_string()];
    if table.is_empty() {
        lines.push("no runs recorded yet: be the first".to_string());
    }
    for (i, s) in table.iter().enumerate() {
        lines.push(format!(
            "{:2}. {:06}  level {:02}  {:12}  {}",
            i + 1,
            s.score,
            s.level,
            s.mode,
            s.date
        ));
    }
    lines.push("".to_string());
    lines.push("Esc back".to_string());
    lines
}

/// Settings screen lines: (label, value) rows with the cursor.
pub fn settings_list(rows: &[(String, String)], selected: usize) -> Vec<String> {
    let mut lines = vec!["SETTINGS".to_string(), "".to_string()];
    for (i, (label, value)) in rows.iter().enumerate() {
        let cursor = if i == selected { "> " } else { "  " };
        lines.push(format!("{cursor}{label:16} {value}"));
    }
    lines.push("".to_string());
    lines.push("Left/Right change · Enter edit · Esc save".to_string());
    lines
}

/// Rebind screen lines.
pub fn rebind_list(
    map: &Keymap,
    selected: usize,
    capture: Option<Action>,
    error: Option<&str>,
) -> Vec<String> {
    let mut lines = vec!["KEY BINDINGS".to_string(), "".to_string()];
    for (i, action) in Action::ALL.iter().enumerate() {
        let cursor = if i == selected { "> " } else { "  " };
        let keys = map
            .keys(*action)
            .iter()
            .map(|k| k.as_str())
            .collect::<Vec<_>>()
            .join(", ");
        let marker = if Some(*action) == capture {
            "  <-- press a key"
        } else {
            ""
        };
        lines.push(format!("{cursor}{:?}: {keys}{marker}", action));
    }
    lines.push("".to_string());
    if let Some(e) = error {
        lines.push(format!("conflict: {e}"));
    }
    lines.push("Enter rebind · Esc back".to_string());
    lines
}

/// Pause menu lines.
pub fn paused(selected: usize, best: u32) -> Vec<String> {
    let mut lines = vec![
        "PAUSED".to_string(),
        format!("BEST   {best:06}"),
        "".to_string(),
    ];
    for (i, item) in PauseItem::ALL.iter().enumerate() {
        let cursor = if i == selected { "> " } else { "  " };
        lines.push(format!("{cursor}{}", item.label()));
    }
    lines
}

/// Game-over panel lines.
pub fn game_over(score: u32, level: u32, rank: Option<usize>) -> Vec<String> {
    let mut lines = vec![
        "GAME OVER".to_string(),
        "".to_string(),
        format!("score {score:06}   level {level:02}"),
    ];
    match rank {
        Some(r) => lines.push(format!("house rank #{r}")),
        None => lines.push("outside the house top 10".to_string()),
    }
    lines.push("".to_string());
    lines.push("Enter title".to_string());
    lines
}

/// Settings summary for the help footer (difficulty/theme names).
pub fn settings_summary(settings: &Settings) -> String {
    format!(
        "{} · {} · {}",
        settings.difficulty.as_str(),
        settings.theme,
        if settings.mute { "muted" } else { "sound on" }
    )
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::screens::SettingsRow;
    use maze_chase_engine::game::Game;

    #[test]
    fn compact_pause_hub_carries_the_best_score() {
        let lines = paused(1, 12_340);
        assert_eq!(lines[0], "PAUSED");
        assert_eq!(lines[1], "BEST   012340");
        assert!(lines.iter().any(|l| l == "  Resume"));
    }

    #[test]
    fn compact_band_keeps_an_active_relish_badge() {
        let mut g = Game::new(1, 1);
        g.relish.active = true;
        g.relish.value = 1000;
        let width = crate::layout::compute(62, 35).top_bar.unwrap().w as usize;
        let bar = top_bar(&g, 0, false, width);
        assert_eq!(width, 56);
        assert!(bar[1].contains("R+1000"), "got {:?}", bar[1]);
        assert!(bar[1].chars().count() <= width, "got {:?}", bar[1]);
    }

    #[test]
    fn hud_bars_render() {
        let g = Game::new(1, 1);
        let bar = top_bar(&g, 0, false, 62);
        assert!(bar[0].contains("SCORE"));
        assert!(bar[0].contains("WICKS"));
        assert!(bar[1].contains("DOTS"));
        let panel = side_panel(&g, 500, "title", "truecolor-cells", false);
        assert!(panel.iter().any(|l| l.contains("500")));
        assert!(panel.iter().any(|l| l.contains("truecolor-cells")));
        assert!(hint("playing", None, None).contains("pause"));
        assert_eq!(hint("playing", Some("relish +500"), None), "relish +500");
    }

    #[test]
    fn menus_pin_content() {
        let t = title(0, Some(900), "kitty-graphics", &[]);
        assert!(t.iter().any(|l| l.contains("Play")));
        assert!(t.iter().any(|l| l.contains("start a hunt in the pond")));
        assert!(t.iter().any(|l| l.contains("Bram heron")));
        assert!(t
            .iter()
            .any(|l| l.contains("clear 445 crumbs + 4 sunseeds")));
        assert!(t.iter().any(|l| l.contains("kitty-graphics")));
        let h = help(0, 35);
        assert!(h.iter().any(|l| l.contains("wardens")));
        let o = game_over(1230, 4, Some(2));
        assert!(o.iter().any(|l| l.contains("rank #2")));
        let card = too_small_card(40, 10, 62, 35);
        assert_eq!(card.len(), 10);
    }

    #[test]
    fn centered_never_overflows() {
        let lines = centered(&["hello".to_string()], 4, 3);
        assert_eq!(lines.len(), 3);
        assert!(lines.iter().all(|l| l.chars().count() <= 4));
    }

    #[test]
    fn help_scroll_clamps_to_body_minus_viewport() {
        // Evaluator finding: repeated Down scrolled the entire help
        // body away. The render clamp keeps the tail line on screen and
        // never overflows a short window.
        let last = crate::screens::HELP_LINES
            .last()
            .copied()
            .expect("help body is not empty");
        let clamped = help(usize::MAX, 35);
        assert_eq!(clamped, help(help_scroll_max(35), 35));
        assert!(
            clamped.iter().any(|l| l.as_str() == last),
            "full body reachable"
        );
        let tiny = help(usize::MAX, 10);
        assert!(
            tiny.iter().any(|l| l.as_str() == last),
            "last body line stays on screen in a short window"
        );
        assert!(tiny.len() <= 10, "clamped help fits the window");
    }

    #[test]
    fn rebind_list_shows_capture() {
        let map = Keymap::defaults();
        let lines = rebind_list(&map, 0, Some(Action::Up), None);
        assert!(lines.iter().any(|l| l.contains("press a key")));
        let _ = SettingsRow::Back;
    }

    #[test]
    fn mode_clock_shows_the_budget_in_panel_and_top_bar() {
        use maze_chase_engine::modes::GameMode;

        let mut sprint = Game::with_mode(7, 1, GameMode::Sprint);
        sprint.mode_t = 42.3;
        let panel = side_panel(&sprint, 0, "off", "truecolor-cells", false);
        assert!(
            panel.iter().any(|l| l == "CLOCK  42.3s / 300s"),
            "sprint side panel must show elapsed against the par: {panel:?}"
        );
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "side panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );
        let bar = top_bar(&sprint, 0, false, 56);
        assert_eq!(bar[2], "MODE SPRINT 42.3s / 300s", "got {:?}", bar[2]);
        assert!(
            bar.iter().all(|l| l.chars().count() <= 56),
            "compact top bar lines must fit a 56-column band: {bar:?}"
        );

        let mut attack = Game::with_mode(7, 1, GameMode::TimeAttack);
        attack.mode_t = 42.3;
        let panel = side_panel(&attack, 0, "off", "truecolor-cells", false);
        assert!(
            panel.iter().any(|l| l == "CLOCK  42.3s / 120s"),
            "time-attack side panel must show elapsed against the limit: {panel:?}"
        );
        let bar = top_bar(&attack, 0, false, 56);
        assert_eq!(bar[2], "MODE TIME-ATTACK 42.3s / 120s", "got {:?}", bar[2]);

        for mode in [GameMode::Classic, GameMode::FrightFrenzy] {
            let mut game = Game::with_mode(7, 1, mode);
            game.mode_t = 42.3;
            let panel = side_panel(&game, 0, "off", "truecolor-cells", false);
            assert!(
                !panel.iter().any(|l| l.starts_with("CLOCK")),
                "{mode:?} runs no clock: {panel:?}"
            );
            let bar = top_bar(&game, 0, false, 56);
            assert!(
                !bar[2].contains("42.3s"),
                "{mode:?} top bar runs no clock: {:?}",
                bar[2]
            );
        }

        for bad in [f32::NAN, f32::INFINITY, f32::NEG_INFINITY, -5.0] {
            sprint.mode_t = bad;
            let panel = side_panel(&sprint, 0, "off", "truecolor-cells", false);
            assert!(
                panel.iter().any(|l| l == "CLOCK  0.0s / 300s"),
                "hostile mode_t {bad} reads as zero: {panel:?}"
            );
        }

        // Long sprint elapsed values still fit the 26-column panel.
        for elapsed in [999.9, 1234.5] {
            sprint.mode_t = elapsed;
            let panel = side_panel(&sprint, 0, "off", "truecolor-cells", false);
            assert!(
                panel.iter().all(|l| l.chars().count() <= 26),
                "sprint clock at {elapsed}s must fit SIDE_PANEL_COLS: {panel:?}"
            );
        }
    }

    #[test]
    fn mode_clock_rides_the_fright_row_in_the_compact_band() {
        use maze_chase_engine::modes::GameMode;

        // Early fright: the counted badge alone is 12 cells, so the
        // elapsed / budget pair appends whole at the 56-cell minimum
        // band, after the turn's own seconds left.
        let mut attack = Game::with_mode(7, 1, GameMode::TimeAttack);
        attack.mode_t = 42.3;
        attack.wardens.start_fright(6.0);
        let bar = top_bar(&attack, 0, false, 56);
        assert_eq!(bar[2], "FRIGHT! 6.0s 42.3s / 120s", "got {:?}", bar[2]);
        assert!(
            bar.iter().all(|l| l.chars().count() <= 56),
            "compact top bar lines must fit a 56-column band: {bar:?}"
        );

        // Flashing tail: the 42-cell readout (label, seconds left, and
        // 30 segments) still carries the pair, worst realistic elapsed
        // and tail second included, exactly filling the minimum band.
        attack.wardens.fright_t = 1.2;
        let bar = top_bar(&attack, 0, false, 56);
        assert!(
            bar[2].starts_with("FRIGHT 1.2s ") && bar[2].ends_with(" 42.3s / 120s"),
            "flashing readout must carry seconds left and the clock pair: {:?}",
            bar[2]
        );
        assert_eq!(
            bar[2].matches('█').count() + bar[2].matches('░').count(),
            30,
            "the meter keeps its 30 segments beside the clock: {:?}",
            bar[2]
        );
        assert_eq!(bar[2].chars().count(), 55, "got {:?}", bar[2]);
        attack.mode_t = 119.9;
        attack.wardens.fright_t = 1.5;
        let bar = top_bar(&attack, 0, false, 56);
        assert!(
            bar[2].starts_with("FRIGHT 1.5s ")
                && bar[2].ends_with(" 119.9s / 120s")
                && bar[2].chars().count() == 56,
            "worst elapsed flashing form exactly fits the minimum band: {:?}",
            bar[2]
        );

        // Reduced-flash flashing banner with its seconds is 49 cells:
        // the pair overflows the minimum band at every elapsed (61
        // cells even at a short one), so the counted readout shows
        // alone there. A wider band carries the pair at short and
        // mid elapsed (61 and exactly 62 cells), and the fallback
        // returns at the worst elapsed.
        attack.mode_t = 42.3;
        attack.wardens.fright_t = 1.2;
        let alone = fright_readout(&attack, true).expect("reduced banner");
        assert_eq!(alone.chars().count(), 49, "got {alone:?}");
        let bar = top_bar(&attack, 0, true, 56);
        assert_eq!(bar[2], alone, "fallback keeps the counted readout");
        attack.mode_t = 9.9;
        let bar = top_bar(&attack, 0, true, 56);
        assert_eq!(
            bar[2], alone,
            "short elapsed still falls back at 56: {:?}",
            bar[2]
        );
        let bar = top_bar(&attack, 0, true, 62);
        assert!(
            bar[2].ends_with(" 9.9s / 120s") && bar[2].chars().count() == 61,
            "a wider band carries the pair beside the banner: {:?}",
            bar[2]
        );
        attack.mode_t = 42.3;
        let bar = top_bar(&attack, 0, true, 62);
        assert!(
            bar[2].ends_with(" 42.3s / 120s") && bar[2].chars().count() == 62,
            "mid elapsed exactly fills a 62-cell wider band: {:?}",
            bar[2]
        );
        attack.mode_t = 119.9;
        let bar = top_bar(&attack, 0, true, 62);
        assert_eq!(
            bar[2], alone,
            "worst elapsed falls back at 62: {:?}",
            bar[2]
        );

        // Sprint opens no fright window in the engine; forced here in
        // the same style as the rect-fit test, the generic timed path
        // appends its par pair. A hostile elapsed reads as zero
        // through the shared mode_clock guard.
        let mut sprint = Game::with_mode(7, 1, GameMode::Sprint);
        sprint.mode_t = 42.3;
        sprint.wardens.start_fright(6.0);
        let bar = top_bar(&sprint, 0, false, 56);
        assert_eq!(bar[2], "FRIGHT! 6.0s 42.3s / 300s", "got {:?}", bar[2]);
        sprint.mode_t = f32::NAN;
        let bar = top_bar(&sprint, 0, false, 56);
        assert_eq!(bar[2], "FRIGHT! 6.0s 0.0s / 300s", "got {:?}", bar[2]);

        // Untimed modes run no clock, so their fright rows are
        // unchanged by the append apart from the seconds left they
        // now carry themselves.
        for mode in [GameMode::Classic, GameMode::FrightFrenzy] {
            let mut game = Game::with_mode(7, 1, mode);
            game.mode_t = 42.3;
            game.wardens.start_fright(6.0);
            let bar = top_bar(&game, 0, false, 56);
            assert_eq!(bar[2], "FRIGHT! 6.0s", "{mode:?} fright row: {:?}", bar[2]);
            game.wardens.fright_t = 1.2;
            let bar = top_bar(&game, 0, false, 56);
            assert!(
                !bar[2].contains("42.3s"),
                "{mode:?} flashing row runs no clock: {:?}",
                bar[2]
            );
        }
    }

    #[test]
    fn relish_countdown_shows_in_panel_and_top_bar() {
        use maze_chase_engine::tuning;

        let mut game = Game::new(1, 1);
        assert_eq!(relish_line(&game), None, "no ripe relish, no line");
        let panel = side_panel(&game, 0, "off", "truecolor-cells", false);
        assert!(
            !panel.iter().any(|l| l.starts_with("RELISH")),
            "an inactive relish paints no row: {panel:?}"
        );
        let bar = top_bar(&game, 0, false, 56);
        assert!(!bar[1].contains("R+"), "got {:?}", bar[1]);

        game.relish.active = true;
        game.relish.value = 1000;
        game.relish.timer = tuning::RELISH_EXPIRE_S;
        assert_eq!(
            relish_line(&game).as_deref(),
            Some("RELISH +1000 9.5s"),
            "a fresh relish reads its full window in tenths"
        );
        let panel = side_panel(&game, 0, "off", "truecolor-cells", false);
        assert!(
            panel.iter().any(|l| l == "RELISH +1000 9.5s"),
            "side panel must show value plus seconds left: {panel:?}"
        );
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "side panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );
        let bar = top_bar(&game, 0, false, 56);
        assert!(
            bar[1].contains("R+1000 9.5s"),
            "compact badge must carry the countdown: {:?}",
            bar[1]
        );
        assert!(
            bar.iter().all(|l| l.chars().count() <= 56),
            "compact top bar lines must fit a 56-column band: {bar:?}"
        );

        game.relish.timer = 2.34;
        assert_eq!(
            relish_line(&game).as_deref(),
            Some("RELISH +1000 2.3s"),
            "the countdown reads tenths as it drains"
        );
        game.relish.timer = 0.0;
        assert_eq!(
            relish_line(&game).as_deref(),
            Some("RELISH +1000 0.0s"),
            "an expired window reads zero, never negative"
        );
        for bad in [f32::NAN, f32::INFINITY, f32::NEG_INFINITY, -5.0] {
            game.relish.timer = bad;
            assert_eq!(
                relish_line(&game).as_deref(),
                Some("RELISH +1000 0.0s"),
                "hostile relish timer {bad} reads as zero"
            );
        }
        game.relish.timer = 99.0;
        assert_eq!(
            relish_line(&game).as_deref(),
            Some("RELISH +1000 9.5s"),
            "an over-long timer clamps to the tuning-table window"
        );

        // Every tier at a fresh window fits the 26-column panel, and
        // the worst tier (5000) still fits the 56-cell compact band
        // at the 62x35 minimum with a fresh 448/449 dots count, where
        // the counted badge measures exactly 56 cells.
        game.relish.timer = tuning::RELISH_EXPIRE_S;
        for value in tuning::RELISH_TIERS {
            game.relish.value = value;
            let line = relish_line(&game).unwrap();
            assert!(
                line.chars().count() <= 26,
                "relish line {line:?} must fit the side panel"
            );
        }
        assert_eq!(game.dots_left(), 448, "probe premise: fresh dots count");
        let bar = top_bar(&game, 0, false, 56);
        assert!(
            bar[1].contains("R+5000 9.5s"),
            "worst tier counted badge must fit the minimum band: {:?}",
            bar[1]
        );
        assert_eq!(
            bar[1].chars().count(),
            56,
            "worst-case counted badge exactly fills the 56-cell band: {:?}",
            bar[1]
        );

        // When the counted form does not fit but the plain one does,
        // the plain badge shows: the countdown never costs the
        // player the relish signal. When neither fits, the badge is
        // omitted exactly as before.
        game.relish.value = 1000;
        let bar = top_bar(&game, 0, false, 54);
        assert!(
            bar[1].contains("R+1000") && !bar[1].contains("9.5s"),
            "value-only fallback in a 54-cell band: {:?}",
            bar[1]
        );
        let bar = top_bar(&game, 0, false, 50);
        assert!(
            !bar[1].contains("R+"),
            "no badge when even the plain form does not fit: {:?}",
            bar[1]
        );
    }

    #[test]
    fn fright_readout_drains_and_names_the_turn_end() {
        let mut g = Game::new(1, 1);
        g.wardens.start_fright(6.0);
        g.wardens.fright_t = 1.2;
        let readout = fright_readout(&g, false).expect("meter in the final window");
        assert!(readout.starts_with("FRIGHT 1.2s "));
        assert_eq!(readout.chars().count(), 12 + 30);
        assert_eq!(readout.matches('█').count(), 24);
        assert_eq!(readout.matches('░').count(), 6);
        let reduced = fright_readout(&g, true).expect("reduced banner");
        assert!(reduced.starts_with("THE TURN ENDS 1.2s "));
        assert_eq!(reduced.chars().count(), 19 + 30);
        assert_eq!(reduced.matches('█').count(), 24);
        assert_eq!(reduced.matches('░').count(), 6);
        g.wardens.fright_t = 2.0;
        let early = fright_readout(&g, false).expect("badge before the warning tail");
        assert_eq!(early, "FRIGHT! 2.0s");
        assert!(!early.contains('█') && !early.contains('░'));
        g.wardens.fright_t = 0.0;
        assert!(fright_readout(&g, false).is_none());
    }

    #[test]
    fn fright_countdown_shows_in_panel_and_top_bar() {
        use maze_chase_engine::modes::GameMode;

        // No turn, no countdown anywhere.
        let mut game = Game::new(1, 1);
        assert_eq!(fright_readout(&game, false), None);
        let panel = side_panel(&game, 0, "off", "truecolor-cells", false);
        assert!(
            !panel.iter().any(|l| l.contains("FRIGHT")),
            "an inactive turn paints no badge: {panel:?}"
        );

        // Early turn: the badge carries the seconds left in tenths,
        // fresh and draining, in both surfaces.
        game.wardens.start_fright(6.0);
        assert_eq!(
            fright_readout(&game, false).as_deref(),
            Some("FRIGHT! 6.0s"),
            "a fresh turn reads its full window in tenths"
        );
        let panel = side_panel(&game, 0, "off", "truecolor-cells", false);
        assert!(
            panel.iter().any(|l| l == "FRIGHT! 6.0s"),
            "side panel must show the seconds left: {panel:?}"
        );
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "side panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );
        let bar = top_bar(&game, 0, false, 56);
        assert_eq!(bar[2], "FRIGHT! 6.0s", "compact badge: {:?}", bar[2]);

        game.wardens.fright_t = 2.34;
        assert_eq!(
            fright_readout(&game, false).as_deref(),
            Some("FRIGHT! 2.3s"),
            "the countdown reads tenths as it drains"
        );
        game.wardens.fright_t = 3.0;
        let bar = top_bar(&game, 0, false, 56);
        assert_eq!(bar[2], "FRIGHT! 3.0s", "drained badge: {:?}", bar[2]);

        // The longest genuine window (level-1 frenzy, 24 s) fits both
        // surfaces: 13 cells in the 26-column panel and the 56-cell
        // compact band.
        let mut frenzy = Game::with_mode(7, 1, GameMode::FrightFrenzy);
        frenzy.wardens.start_fright(24.0);
        assert_eq!(
            fright_readout(&frenzy, false).as_deref(),
            Some("FRIGHT! 24.0s")
        );
        let panel = side_panel(&frenzy, 0, "off", "truecolor-cells", false);
        assert!(
            panel.iter().any(|l| l == "FRIGHT! 24.0s"),
            "frenzy side panel must show the seconds left: {panel:?}"
        );
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "frenzy panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );
        let bar = top_bar(&frenzy, 0, false, 56);
        assert_eq!(
            bar[2], "FRIGHT! 24.0s",
            "frenzy compact badge: {:?}",
            bar[2]
        );

        // Flashing tail: the seconds ride the label before the meter,
        // so the panel wrap keeps them on the label line (18 cells
        // for the reduced banner) and the meter still wraps to two
        // 15-segment lines: three panel lines, exactly as before.
        game.wardens.fright_t = 1.2;
        let lines = fright_lines(&game, false, 26);
        assert_eq!(lines.len(), 3, "flashing panel lines: {lines:?}");
        assert_eq!(lines[0], "FRIGHT 1.2s", "label line: {lines:?}");
        assert_eq!(
            lines[1].matches('█').count() + lines[1].matches('░').count(),
            15,
            "first meter line keeps 15 segments: {lines:?}"
        );
        assert_eq!(
            lines[2].matches('█').count() + lines[2].matches('░').count(),
            15,
            "second meter line keeps 15 segments: {lines:?}"
        );
        let reduced = fright_lines(&game, true, 26);
        assert_eq!(
            reduced.len(),
            3,
            "reduced flashing panel lines: {reduced:?}"
        );
        assert_eq!(reduced[0], "THE TURN ENDS 1.2s", "banner line: {reduced:?}");
        let panel = side_panel(&game, 0, "off", "truecolor-cells", true);
        assert!(
            panel.iter().any(|l| l == "THE TURN ENDS 1.2s"),
            "reduced side panel must show the seconds left: {panel:?}"
        );
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "reduced panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );
        let bar = top_bar(&game, 0, false, 56);
        assert!(
            bar[2].starts_with("FRIGHT 1.2s ") && bar[2].chars().count() == 42,
            "flashing compact readout: {:?}",
            bar[2]
        );
        let bar = top_bar(&game, 0, true, 56);
        assert!(
            bar[2].starts_with("THE TURN ENDS 1.2s ") && bar[2].chars().count() == 49,
            "reduced flashing compact readout: {:?}",
            bar[2]
        );
        assert!(
            bar.iter().all(|l| l.chars().count() <= 56),
            "compact top bar lines must fit a 56-column band: {bar:?}"
        );

        // Hostile window lengths read as zero while the (valid) timer
        // still shows the badge, and an over-long timer clamps to the
        // window that started the turn, mirroring the desktop helper.
        for bad_total in [0.0, -5.0, f32::NAN, f32::INFINITY, f32::NEG_INFINITY] {
            game.wardens.fright_t = 3.0;
            game.wardens.fright_total = bad_total;
            assert_eq!(
                fright_readout(&game, false).as_deref(),
                Some("FRIGHT! 0.0s"),
                "hostile fright_total {bad_total} reads as zero"
            );
        }
        game.wardens.fright_total = 6.0;
        game.wardens.fright_t = 99.0;
        assert_eq!(
            fright_readout(&game, false).as_deref(),
            Some("FRIGHT! 6.0s"),
            "an over-long timer clamps to the started window"
        );
        game.wardens.fright_t = 1.2;
        game.wardens.fright_total = 1.0;
        assert!(
            fright_readout(&game, false)
                .expect("clamped tail readout")
                .starts_with("FRIGHT 1.0s "),
            "an over-long tail timer clamps to the started window too"
        );
        for bad in [f32::NAN, f32::NEG_INFINITY, -5.0, 0.0] {
            game.wardens.fright_t = bad;
            game.wardens.fright_total = 6.0;
            assert_eq!(
                fright_readout(&game, false),
                None,
                "hostile fright_t {bad} is not active and paints no badge"
            );
        }
        // An infinite timer counts as active (`> 0`) but the seconds
        // guard reads it as zero, exactly like the desktop helper.
        game.wardens.fright_t = f32::INFINITY;
        assert_eq!(
            fright_readout(&game, false).as_deref(),
            Some("FRIGHT! 0.0s"),
            "an infinite timer reads as zero seconds"
        );
    }

    #[test]
    fn fright_readout_and_hud_bars_fit_their_rects() {
        use maze_chase_engine::modes::GameMode;

        let mut g = Game::new(1, 1);
        g.wardens.start_fright(6.0);
        g.wardens.fright_t = 1.2;

        let panel = side_panel(&g, 0, "off", "truecolor-cells", true);
        assert!(
            panel.iter().all(|l| l.chars().count() <= 26),
            "side panel lines must fit SIDE_PANEL_COLS: {panel:?}"
        );

        g.mode = GameMode::Sprint;
        g.mode_t = 60.0;
        let bar = top_bar(&g, 0, true, 56);
        assert!(
            bar.iter().all(|l| l.chars().count() <= 56),
            "compact top bar lines must fit a 56-column band: {bar:?}"
        );
        assert!(bar[2].contains("TURN ENDS"), "got {:?}", bar[2]);
        assert!(bar[1].contains("DOTS"), "got {:?}", bar[1]);
        assert_eq!(
            bar[1].matches('█').count() + bar[1].matches('░').count(),
            30
        );
    }
}
