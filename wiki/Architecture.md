# Architecture Deep Dive

## 🏗️ System Design

```
┌─────────────────────────────────────────────────────────┐
│                   Qt Quick UI Layer (QML)               │
│  ┌────────────────────────────────────────────────────┐ │
│  │  Main.qml                                          │ │
│  │  ├─ Glass Dashboard (tiles + state strip)         │ │
│  │  ├─ Controls (Start/Stop, Reset, Settings)        │ │
│  │  └─ Settings Dialog                               │ │
│  └────────────────────────────────────────────────────┘ │
└──────────────────┬──────────────────────────────────────┘
                   │ (Qt signals/slots)
                   ↓
┌─────────────────────────────────────────────────────────┐
│              Backend Logic Layer (C++)                  │
│  ┌────────────────────────────────────────────────────┐ │
│  │  PomodoroModel                                     │ │
│  │  ├─ Timer management (QTimer @ 1s)               │ │
│  │  ├─ State machine (idle/working/breaking)        │ │
│  │  ├─ SQLite database access                       │ │
│  │  ├─ System notifications (D-Bus)                 │ │
│  │  └─ Settings persistence (QSettings)             │ │
│  └────────────────────────────────────────────────────┘ │
│                                                          │
│  ┌────────────────────────────────────────────────────┐ │
│  │  DashboardModel (base class)                       │ │
│  │  ├─ Metric publishing (cards list)               │ │
│  │  ├─ History tracking (90-sample buffer)          │ │
│  │  ├─ Theme management (colors, glass)             │ │
│  │  └─ Changed signals                              │ │
│  └────────────────────────────────────────────────────┘ │
│                                                          │
│  ┌────────────────────────────────────────────────────┐ │
│  │  Translator (i18n)                                │ │
│  │  └─ EN/PL JSON catalogs                          │ │
│  └────────────────────────────────────────────────────┘ │
└──────────────────┬──────────────────────────────────────┘
                   │ (File I/O)
                   ↓
┌─────────────────────────────────────────────────────────┐
│                  Persistence Layer                      │
│  ┌────────────────────────────────────────────────────┐ │
│  │  SQLite Database (pomidora.db)                    │ │
│  │  ├─ sessions table (history)                      │ │
│  │  └─ settings table (config)                       │ │
│  └────────────────────────────────────────────────────┘ │
│  ┌────────────────────────────────────────────────────┐ │
│  │  QSettings (.config/jarohull/pomo.conf)          │ │
│  │  ├─ window size/position                          │ │
│  │  ├─ user preferences                              │ │
│  │  └─ theme choice                                  │ │
│  └────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────┘
```

---

## 📊 Data Model

### PomodoroModel Class Diagram

```
QObject (Qt)
    ↑
    │
DashboardModel
    ↑
    │
PomodoroModel
├─ Q_PROPERTY state: QString (idle/working/breaking)
├─ Q_PROPERTY workTime: int (minutes)
├─ Q_PROPERTY breakTime: int (minutes)
├─ Q_PROPERTY sessionsToday: int (read-only)
├─ Q_PROPERTY sessionsWeek: int (read-only)
│
├─ Signals
│   ├─ stateChanged()
│   ├─ workTimeChanged()
│   ├─ breakTimeChanged()
│   ├─ sessionsUpdated()
│   └─ sessionComplete()
│
├─ Public Slots
│   ├─ startStop()
│   ├─ reset()
│   └─ configure(workMin, breakMin)
│
└─ Private
    ├─ onTimerTick()
    ├─ initDatabase()
    ├─ saveSession(duration)
    ├─ updateDisplay()
    ├─ notifySessionComplete()
    ├─ loadSettings()
    └─ saveSettings()
```

---

## ⏱️ Timer State Machine

```
┌────────┐
│  IDLE  │◄──────────────────────┐
└───┬────┘                        │
    │                             │
    │ startStop()                 │
    │                             │
    ▼                             │
┌──────────┐                      │
│ WORKING  │───time_up───┐        │
│ (25 min) │             │        │
└──────────┘             │        │
                         │        │
                         ▼        │
                    ┌──────────┐  │
                    │  BREAK   │  │
                    │ (5 min)  │  │
                    └────┬─────┘  │
                         │        │
                    time_up()     │
                         │        │
                         └────────┘
                      
Transitions:
- IDLE → WORKING: startStop()
- WORKING → BREAK: timer ends, increment counter
- BREAK → IDLE: timer ends
- Any → IDLE: reset()
- Any → pause: startStop() (only while running)
```

---

## 🗄️ Database Schema

### sessions table

```sql
CREATE TABLE sessions (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  start_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  duration INTEGER NOT NULL,  -- seconds
  category TEXT               -- "work" or "break"
);
```

**Example queries:**
```sql
-- Today's sessions
SELECT COUNT(*) FROM sessions 
WHERE date(start_time) = date('now');

-- Weekly stats
SELECT SUM(duration)/60 as hours, COUNT(*) as sessions
FROM sessions 
WHERE start_time >= datetime('now', '-7 days');

-- Last 10 sessions
SELECT * FROM sessions ORDER BY start_time DESC LIMIT 10;
```

### settings table

```sql
CREATE TABLE settings (
  key TEXT PRIMARY KEY,
  value TEXT
);
```

**Keys:**
- `workTime` - minutes (default 25)
- `breakTime` - minutes (default 5)

---

## 🔄 Data Flow: Timer Tick

```
1. QTimer fires (every 1s)
   │
   ├─ PomodoroModel::onTimerTick()
   │   ├─ m_timeLeft--
   │   │
   │   ├─ if (m_timeLeft == 0)
   │   │   ├─ Change state
   │   │   ├─ Save to SQLite
   │   │   └─ Emit stateChanged()
   │   │
   │   └─ updateDisplay()
   │
   ├─ publish("timer", "24:35", "mm:ss", "...")
   │   └─ Emit DashboardModel::changed()
   │
   └─ QML detects changed() signal
       └─ Main.qml updates UI
           ├─ Timer display updates
           ├─ Progress bar animates
           └─ Counters refresh
```

---

## 🎨 UI Rendering Pipeline

```
1. Main.qml ApplicationWindow
   │
   ├─ Glass background (Rectangle with gradient)
   │   └─ Soft light effects (2x radial gradients)
   │
   ├─ GridLayout (2 columns)
   │   │
   │   ├─ Timer Tile (left, spans 2 rows)
   │   │   └─ feed.card("timer") → display mm:ss
   │   │
   │   ├─ Counter Tile (right, top)
   │   │   └─ feed.card("counter") → show sessions
   │   │
   │   └─ Status Tile (right, bottom)
   │       └─ feed.card("status") → working/breaking badge
   │
   └─ Control Buttons (bottom)
       ├─ Start/Stop → feed.startStop()
       ├─ Reset → feed.reset()
       └─ Settings → settingsDialog.open()
```

---

## 🌐 Internationalization (i18n)

### Language Files Structure

```json
{
  "Timer": "Timer",
  "Sessions": "Sessions",
  "Start": "Start",
  "Working...": "Working...",
  ...
}
```

### Runtime Language Selection

```cpp
// At startup
Translator i18n;
i18n.setChoice("auto");  // or "en", "pl"

// QML uses
Text { text: i18n.tr("Timer") }
```

---

## 📱 System Integration

### D-Bus Notifications

```cpp
QDBusMessage msg = QDBusMessage::createMethodCall(
  "org.freedesktop.Notifications",
  "/org/freedesktop/Notifications",
  "org.freedesktop.Notifications",
  "Notify"
);
msg << "pomo" << 0u << "dialog-information" 
    << "Break Time!" << "5 minute break" ...
QDBusConnection::sessionBus().call(msg);
```

### Qt Settings (QSettings)

```cpp
QSettings settings("jarohull", "pomo");
settings.setValue("workTime", 25);
settings.sync();
```

---

## 🔌 Qt Signals & Slots

**Connections in PomodoroModel:**
```cpp
connect(&m_timer, &QTimer::timeout, 
        this, &PomodoroModel::onTimerTick);

connect(this, &DashboardModel::changed,
        qmlContext, [](){ /* re-render */ });
```

**QML Signal Handlers:**
```qml
Connections { 
  target: feed
  function onStateChanged() { 
    updateDisplay() 
  }
}

Connections {
  target: feed
  function onChanged() {
    win.revision++  // force re-render
  }
}
```

---

## ⚙️ Build System

**Qt Project File (pomo.pro):**
```qmake
QT += core gui qml quick quickcontrols2 dbus sql
CONFIG += c++17 release
TARGET = pomo
TEMPLATE = app

HEADERS += src/pomodoromodel.h ...
SOURCES += src/main.cpp ...
RESOURCES += src/resources.qrc
```

**Resource Bundle (resources.qrc):**
- Embeds QML files
- Makes UI accessible as `qrc:/qml/Main.qml`

---

## 🚀 Launch Sequence

```
main()
  │
  ├─ QGuiApplication app
  │
  ├─ PomodoroModel model
  │   ├─ initDatabase()
  │   ├─ loadSettings()
  │   ├─ addMetric("timer", ...)
  │   └─ start(1000)  // sampling @ 1s
  │
  ├─ Translator i18n
  │   └─ setChoice("auto")
  │
  ├─ QQmlApplicationEngine engine
  │   ├─ setContextProperty("feed", &model)
  │   ├─ setContextProperty("i18n", &i18n)
  │   └─ load("qrc:/qml/Main.qml")
  │
  └─ app.exec()  // Event loop
```

---

## 📈 Performance Considerations

- **Timer resolution:** 1s (QTimer, not busyloop)
- **History buffer:** 90 samples (rolling window)
- **UI update rate:** Synced with timer (1 FPS)
- **Memory footprint:** ~20MB at runtime
- **Database:** Lazy writes (batch on session end)

---

For more details, see the [source code](../src/).
