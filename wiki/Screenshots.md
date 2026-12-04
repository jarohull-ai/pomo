# Screenshots & UI Preview

## 📸 Main Window Layout

```
╔════════════════════════════════════════════════════════════╗
║  🍅 Pomodoro Timer · Focus in intervals                  ║ 09:42:15
╠════════════════════════════════════════════════════════════╣
║                                                            ║
║  ┌────────────────────────────────┐  ┌──────────────────┐ ║
║  │  TIMER                         │  │ SESSIONS         │ ║
║  │                                │  │  5               │ ║
║  │        24:35                   │  │  today           │ ║
║  │  (mm:ss - large display)       │  │                  │ ║
║  │                                │  │  Week: 23        │ ║
║  │ ████████░░░░░░░░░░░░ 58%      │  └──────────────────┘ ║
║  │ Working...                     │  ┌──────────────────┐ ║
║  │  (Last 5 min remaining)        │  │ STATUS           │ ║
║  │                                │  │  🔴 WORKING      │ ║
║  │  Glass morphism effect         │  │  Stay focused    │ ║
║  │  Soft gradient lighting        │  │                  │ ║
║  └────────────────────────────────┘  └──────────────────┘ ║
║                                                            ║
║  [START] [RESET] ...................... [SETTINGS]      ║
║                                                            ║
╚════════════════════════════════════════════════════════════╝
```

---

## 🎨 UI Components

### Timer Tile (Main)
```
┌─────────────────────────────────┐
│ TIMER                           │
│                                 │
│          24:35                  │
│       (mm:ss, large)            │
│                                 │
│ ████████░░░░░░░░░░░░ 58%       │
│ Working...                      │
│ (Activity description)          │
│                                 │
└─────────────────────────────────┘
  Color: Cyan accent (#31f7a5)
  Font:  monospace, light weight
```

### Counter Tile
```
┌──────────────────┐
│ SESSIONS         │
│ 5                │
│ (large number)   │
│                  │
│ Week: 23         │
└──────────────────┘
  Color: Light cyan (#4fc3ff)
```

### Status Tile
```
┌──────────────────┐
│ STATUS           │
│ 🔴 WORKING       │
│ (badge + color)  │
│                  │
│ Stay focused     │
└──────────────────┘
  Color: Dynamic (red when working, green on break)
```

---

## 🌙 Glass Effect Details

The app uses glass morphism design:

```
Background:
  ┌─ Very dark blue: #101c24
  ├─ Glass layer: rgba(0.018, 0.035, 0.055, 0.83)
  ├─ Soft light effect (cyan gradient)
  └─ Soft light effect (blue gradient)

Tiles:
  ├─ Semi-transparent rectangles
  ├─ Soft borders (20% accent color)
  ├─ Rounded corners (12-16px)
  └─ No shadows (pure glass)
```

---

## 🎞️ User Interaction Flow

```
1. START STATE
   Timer: 25:00
   Status: READY
   Button: [START]

2. AFTER CLICKING START
   Timer: 24:59, 24:58, ...
   Status: WORKING (red)
   Button: [PAUSE]
   Progress: animated progress bar

3. AFTER 25 MINUTES
   ➜ Notification: "Break Time!"
   ➜ Sound (optional system bell)
   
4. BREAK STATE
   Timer: 5:00
   Status: BREAK (green)
   Progress: starts at 0%

5. AFTER 5 MINUTES
   ➜ Notification: "Work Time!"
   ➜ Counter increments (5 → 6)
   
6. BACK TO START
   Ready for next session
```

---

## 🌍 Language Support

### English View
```
┌──────────────────┐
│ Timer            │
│ Sessions         │
│ Status           │
│ [START] [RESET]  │
└──────────────────┘
```

### Polish View
```
┌──────────────────┐
│ Zegar            │
│ Sesje            │
│ Status           │
│ [Start] [Reset]  │
└──────────────────┘
```

Switch at runtime with: `POMO_LANG=pl ./build/pomo`

---

## 🎮 Settings Dialog

```
╔═══════════════════════════╗
║  SETTINGS                 ║
╠═══════════════════════════╣
║                           ║
║ Work time (minutes)       ║
║ [████████████░░░] 25 min  ║
║                           ║
║ Break time (minutes)      ║
║ [█████░░░░░░░░░░] 5 min   ║
║                           ║
║ [Close]                   ║
╚═══════════════════════════╝
```

Adjust with sliders or type values directly.

---

## 📊 Statistics View

```
Daily Statistics:
  Sessions: 5
  Total time: 2h 5m
  
Weekly Statistics:
  Sessions: 23
  Total time: 11h 30m
  Average per day: 1h 38m
```

Visible in the "Weekly" tile.

---

## 🖥️ How to Take Screenshots

### On Linux with GNOME/KDE:
```bash
# Screenshot full window
gnome-screenshot -w

# Screenshot selected area
gnome-screenshot -a

# Using Flameshot
flameshot gui

# Simple: use Print key
# Saves to ~/Pictures/
```

### Then:
1. Run the app: `./build/pomo`
2. Take screenshots in different states:
   - Timer showing 25:00 (ready)
   - Timer showing 15:30 (working)
   - Settings dialog open
   - Different themes/languages
3. Save as `screenshot-*.png` in `wiki/images/`

---

## 🎨 Visual Themes

### Default (Omarchy - Cyan)
- Accent: `#31f7a5` (cyan)
- Background: `#101c24` (dark blue)

### Ice Theme
- Accent: `#70ddff` (light cyan)
- Background: `#0a1419` (darker blue)

### Amber Theme
- Accent: `#ffbb66` (golden)
- Background: `#1a1410` (dark brown)

---

## 📱 Responsive Design

The UI adapts to window size:

```
MIN: 600x500 px (compact)
  └─ Single column layout
  └─ Smaller fonts

MEDIUM: 800x600 px (default)
  └─ Two column layout
  └─ Normal fonts

MAX: 1200x800 px (full)
  └─ Spacious layout
  └─ All details visible
```

---

## ✨ Animation Details

### Timer Progress Bar
- Smooth animation over 1 second
- Color changes: cyan (working) → green (break)

### State Transitions
- Fade-in notifications
- Color change to badge
- Number increments with pulse

### Hover Effects
- Buttons highlight on hover
- Tiles glow slightly
- Cursor changes

---

**Screenshots coming soon!**  
If you have good screenshots to contribute, [open an Issue](https://github.com/jarohull-ai/pomo/issues) with images.
