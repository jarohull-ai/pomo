#include "pomodoromodel.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QStandardPaths>
#include <QDir>
#include <QSettings>
#include <QDBusConnection>
#include <QDBusMessage>

PomodoroModel::PomodoroModel(QObject *parent)
    : DashboardModel("jarohull", "pomo", 90, parent),
      m_state("idle"),
      m_workTime(25),
      m_breakTime(5),
      m_timeLeft(0),
      m_sessionsThisSession(0)
{
    initDatabase();
    loadSettings();

    // Setup tiles
    addMetric("timer", tr("Timer"), "mm:ss", "#31f7a5");
    addMetric("counter", tr("Sessions"), "today", "#4fc3ff");
    addMetric("status", tr("Status"), "state", "#b18cff");
    addMetric("weekly", tr("Weekly"), "total", "#2fe0d0");

    // Timer signal
    connect(&m_timer, &QTimer::timeout, this, &PomodoroModel::onTimerTick);

    setTitle(tr("Pomodoro Timer"));
    setSubtitle(tr("Focus in intervals"));

    // Start sampling
    start(1000);  // Update UI every 1 second
}

PomodoroModel::~PomodoroModel()
{
    if (m_db.isOpen())
        m_db.close();
}

void PomodoroModel::setState(const QString &s)
{
    if (m_state == s) return;
    m_state = s;
    emit stateChanged();
}

void PomodoroModel::setWorkTime(int t)
{
    if (m_workTime == t) return;
    m_workTime = qMax(5, qMin(t, 60));  // 5-60 minutes
    emit workTimeChanged();
    saveSettings();
}

void PomodoroModel::setBreakTime(int t)
{
    if (m_breakTime == t) return;
    m_breakTime = qMax(1, qMin(t, 30));  // 1-30 minutes
    emit breakTimeChanged();
    saveSettings();
}

int PomodoroModel::sessionsToday() const
{
    if (!m_db.isOpen()) return 0;

    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM sessions WHERE date(start_time) = date('now')");
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}

int PomodoroModel::sessionsWeek() const
{
    if (!m_db.isOpen()) return 0;

    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM sessions WHERE start_time >= datetime('now', '-7 days')");
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}

void PomodoroModel::startStop()
{
    if (m_state == "idle") {
        // Start working
        setState("working");
        m_timeLeft = m_workTime * 60;
        m_sessionStart = QDateTime::currentDateTime();
        m_timer.start(1000);  // Tick every second
    } else if (m_state == "working" || m_state == "breaking") {
        // Pause
        m_timer.stop();
        setState("idle");
    }
}

void PomodoroModel::reset()
{
    m_timer.stop();
    setState("idle");
    m_timeLeft = 0;
    updateDisplay();
}

void PomodoroModel::configure(int workMin, int breakMin)
{
    setWorkTime(workMin);
    setBreakTime(breakMin);
}

void PomodoroModel::sample()
{
    // This is called every 1s by the base class timer
    updateDisplay();
}

void PomodoroModel::onTimerTick()
{
    if (m_state == "idle")
        return;

    m_timeLeft--;

    if (m_timeLeft <= 0) {
        // Session complete
        if (m_state == "working") {
            m_sessionsThisSession++;
            saveSession(m_workTime * 60);
            notifySessionComplete();
            emit sessionsUpdated();

            // Switch to break
            setState("breaking");
            m_timeLeft = m_breakTime * 60;
            m_sessionStart = QDateTime::currentDateTime();
        } else {
            // Break complete
            setState("idle");
            m_timeLeft = 0;
            m_timer.stop();
            notifySessionComplete();
        }
    }

    updateDisplay();
}

void PomodoroModel::initDatabase()
{
    QString dbPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dbPath);

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath + "/pomidora.db");

    if (!m_db.open()) {
        qWarning() << "Failed to open DB:" << m_db.lastError().text();
        return;
    }

    // Create tables if not exist
    QSqlQuery q;

    q.exec("CREATE TABLE IF NOT EXISTS sessions ("
           "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "  start_time DATETIME DEFAULT CURRENT_TIMESTAMP,"
           "  duration INTEGER,"
           "  category TEXT"
           ")");

    q.exec("CREATE TABLE IF NOT EXISTS settings ("
           "  key TEXT PRIMARY KEY,"
           "  value TEXT"
           ")");
}

void PomodoroModel::saveSession(int duration)
{
    if (!m_db.isOpen()) return;

    QSqlQuery q;
    q.prepare("INSERT INTO sessions (start_time, duration, category) VALUES (?, ?, ?)");
    q.addBindValue(m_sessionStart);
    q.addBindValue(duration);
    q.addBindValue("work");

    if (!q.exec())
        qWarning() << "Failed to save session:" << q.lastError().text();
}

void PomodoroModel::updateDisplay()
{
    int minutes = m_timeLeft / 60;
    int seconds = m_timeLeft % 60;
    QString timeStr = QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));

    // Calculate progress (0-100)
    int totalTime = (m_state == "working" ? m_workTime : m_breakTime) * 60;
    int progress = totalTime > 0 ? (100 * (totalTime - m_timeLeft)) / totalTime : 0;

    // Timer tile
    publish("timer", timeStr, "mm:ss",
            m_state == "working" ? tr("Working...") : tr("Break time..."),
            progress);

    // Counter tile
    publish("counter", QString::number(m_sessionsThisSession), "today",
            QString("Week: %1").arg(sessionsWeek()), m_sessionsThisSession);

    // Status tile (working=red, breaking=green, idle=gray)
    QString statusLabel;
    int statusValue = 0;
    QString statusDetail;

    if (m_state == "idle") {
        statusLabel = tr("Ready");
        statusValue = 0;
        statusDetail = tr("Click to start");
    } else if (m_state == "working") {
        statusLabel = tr("Working");
        statusValue = 75;
        statusDetail = tr("Stay focused");
    } else {
        statusLabel = tr("Break");
        statusValue = 25;
        statusDetail = tr("Take a moment");
    }

    publish("status", statusLabel, "state", statusDetail, statusValue);

    // Weekly tile
    publish("weekly", QString::number(sessionsWeek()), "sessions",
            QString("Today: %1").arg(sessionsToday()), sessionsWeek());
}

void PomodoroModel::notifySessionComplete()
{
    // Try to send D-Bus notification
    QDBusMessage msg = QDBusMessage::createMethodCall(
        "org.freedesktop.Notifications",
        "/org/freedesktop/Notifications",
        "org.freedesktop.Notifications",
        "Notify");

    QString title = m_state == "working" ? tr("Break Time!") : tr("Work Time!");
    QString body = m_state == "working" ? tr("5 minute break") : tr("Let's focus!");

    msg << "pomo" << 0u << "dialog-information" << title << body
        << QStringList() << QVariantMap() << -1;

    QDBusConnection::sessionBus().call(msg);

    // Also try system bell
    printf("\a");  // Terminal bell
}

void PomodoroModel::loadSettings()
{
    QSettings settings("jarohull", "pomo");
    m_workTime = settings.value("workTime", 25).toInt();
    m_breakTime = settings.value("breakTime", 5).toInt();
}

void PomodoroModel::saveSettings()
{
    QSettings settings("jarohull", "pomo");
    settings.setValue("workTime", m_workTime);
    settings.setValue("breakTime", m_breakTime);
    settings.sync();
}
