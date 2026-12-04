# 🤝 Contributing to Pomodoro Timer

Thanks for your interest in contributing to Pomodoro Timer! Every pull request, bug report, and suggestion is welcome.

## 🚀 Getting Started

### Developer Setup

```bash
# Clone repo
git clone https://github.com/jarohull-ai/pomo.git
cd pomo

# Build
./bin/build

# Run
./build/pomo

# (Optional) Run tests
./bin/test
```

## 📝 Workflow

1. **Fork** the repo on GitHub
2. **Clone** your fork locally
3. **Branch**: `git checkout -b feature/my-awesome-feature`
4. **Commit**: `git commit -m "Add my awesome feature"`
5. **Push**: `git push origin feature/my-awesome-feature`
6. **Pull Request**: Open PR on GitHub

### Commit Messages

Use **imperative style**:

```
Good:   "Add dark theme support"
Bad:    "Added dark theme" or "Adds dark theme"

Good:   "Fix timer not stopping on break end"
Bad:    "Fixed bug" or "Bug fix"
```

Format:
```
<type>: <description>

<optional body explaining why>

Closes #<issue-number> (if applicable)
```

**Types:** `feat`, `fix`, `refactor`, `docs`, `style`, `test`, `chore`

## 🐛 Found a Bug?

1. **Check Issues** - it might already be reported
2. **Open an Issue** with:
   - Clear description
   - Steps to reproduce
   - Expected vs actual behavior
   - System info (OS, Qt version, etc.)

**Good bug report:**
```
Title: Timer doesn't pause when window loses focus

Steps:
1. Start timer
2. Click outside window
3. Wait 10 seconds
4. Click back

Expected: Timer paused
Actual: Timer continued counting

Environment: Arch Linux, Qt 6.12
```

## 💡 Feature Requests

1. **Open an Issue or Discussion**
2. Describe the use case
3. Explain the benefit

**Good feature request:**
```
Title: Add preset configurations for different work styles

Use case: Developers often need different Pomodoro times
- Traditional: 25/5
- Short focus: 15/3
- Deep work: 50/10

Suggestion: "Preset" dropdown in Settings
```

## 👨‍💻 Code Contributions

### Code Style

**C++:**
```cpp
// Class names: PascalCase
class PomodoroModel : public DashboardModel {
    
// Methods: camelCase
void startStop();
void resetTimer();

// Members: m_camelCase
int m_workTime;
QString m_state;

// Constants: UPPER_SNAKE_CASE
const int DEFAULT_WORK_TIME = 25;
};
```

**QML:**
```qml
// Components: PascalCase
Rectangle {
    // Properties: camelCase
    property int tileHeight: 180
    
    // Methods: camelCase
    function updateDisplay() { }
}
```

### Formatting

```bash
# Install clang-format
sudo pacman -S clang-tools

# Format C++ files
clang-format -i src/*.cpp src/*.h
```

### Documentation

- Add docs for public functions
- Use Qt documentation style:

```cpp
/**
 * Starts the Pomodoro timer.
 * 
 * \note Transitions state from "idle" to "working"
 * \see stopTimer()
 */
void startTimer();
```

Document **why**, not **what**:

```cpp
// BAD
// Set timer to 1500 seconds
int timerDuration = 1500;

// GOOD
// Use 25 minutes (standard Pomodoro) for first-time users
// to ensure good UX
int timerDuration = 25 * 60;
```

## 🧪 Testing

Before submitting a PR:

```bash
# Build succeeds
./bin/build

# No warnings
./bin/build 2>&1 | grep -i warning

# Tests pass
./bin/test
```

## 🔄 PR Review Process

1. **GitHub Actions** checks:
   - Build succeeds
   - Tests pass
   - No obvious issues

2. **Maintainer review:**
   - Code quality
   - Design alignment
   - Documentation

3. **Feedback:**
   - Change requests
   - Suggestions
   - Questions

4. **Merge** when approved!

## 🎓 Pro Tips

> Small PRs are better than large ones. My biggest PR was 500 lines and took 2 weeks to review. Now I keep them <100 lines.

## ❓ Questions?

- 💬 **GitHub Discussions** - best for questions
- 📧 **Email** - jarohull@gmail.com
- 🐛 **GitHub Issues** - bugs and features

---

## Code of Conduct

- Be nice
- Respect others
- Mistakes happen - it's OK
- Learn from each other

---

**Happy contributing! 🍅**
