#pragma once

// ── PID tuning ───────────────────────────────────────────────────
#define KP            25.0f   // proportional gain — increase to tighten turns
#define KI             0.0f   // integral (unused for basic follow, enable if drifting)
#define KD             0.0f   // derivative (enable for smoother cornering)

// ── Speed ────────────────────────────────────────────────────────
#define BASE_SPEED     180    // 0–255, straight-line cruise speed
#define MAX_SPEED      255    // maximum motor PWM value

// ── Line polarity ────────────────────────────────────────────────
// Set to 1 if your track is a DARK line on a LIGHT surface (default)
// Set to 0 if your track is a LIGHT line on a DARK surface
#define LINE_IS_DARK     1

// ── OLED ─────────────────────────────────────────────────────────
#define SCREEN_W       128
#define SCREEN_H        64
#define OLED_ADDR     0x3C   // try 0x3D if screen stays blank
