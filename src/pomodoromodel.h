#pragma once

#include "dashboardmodel.h"
#include <QTimer>
#include <QSqlDatabase>
#include <QDateTime>

class PomodoroModel : public DashboardModel {
    Q_OBJECT
    Q_PROPERTY(QString state READ state WRITE setState NOTIFY stateChanged)
    Q_PROPERTY(int workTime READ workTime WRITE setWorkTime NOTIFY workTimeChanged)
    Q_PROPERTY(int breakTime READ breakTime WRITE setBreakTime NOTIFY breakTimeChanged)
    Q_PROPERTY(int sessionsToday READ sessionsToday NOTIFY sessionsUpdated)
    Q_PROPERTY(int sessionsWeek READ sessionsWeek NOTIFY sessionsUpdated)

public:
    explicit PomodoroModel(QObject *parent = nullptr);
    ~PomodoroModel();

    QString state() const { return m_state; }
    void setState(const QString &s);

    int workTime() const { return m_workTime; }
    void setWorkTime(int t);

    int breakTime() const { return m_breakTime; }
    void setBreakTime(int t);

    int sessionsToday() const;
    int sessionsWeek() const;

    Q_INVOKABLE void startStop();
    Q_INVOKABLE void reset();
    Q_INVOKABLE void configure(int workMin, int breakMin);

signals:
    void stateChanged();
    void workTimeChanged();
    void breakTimeChanged();
    void sessionsUpdated();
    void sessionComplete();

protected:
    void sample() override;

private slots:
    void onTimerTick();

private:
    void initDatabase();
    void saveSession(int duration);
    void updateDisplay();
    void notifySessionComplete();
    void loadSettings();
    void saveSettings();

    QString m_state;  // "idle", "working", "breaking"
    int m_workTime;   // minutes
    int m_breakTime;  // minutes
    int m_timeLeft;   // seconds
    int m_sessionsThisSession;  // counter

    QTimer m_timer;
    QSqlDatabase m_db;
    QDateTime m_sessionStart;
};
