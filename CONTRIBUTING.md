# 🤝 Contributing to Pomodoro Timer

Dzięki za zainteresowanie wkładem w Pomodoro Timer! Każdy pull request, bug report, i sugestia są mile widziane.

## 🚀 Jak zacząć?

### Setup developerski

```bash
# Clone repo
git clone https://github.com/jarohull-ai/pomo.git
cd pomo

# Build
./bin/build

# Run
./build/pomo

# (Opcjonalnie) Run testy
./bin/test
```

## 📝 Workflow

1. **Fork** repo na swoim GitHubie
2. **Clone** fork lokalnie
3. **Branch**: `git checkout -b feature/my-awesome-feature`
4. **Commit**: `git commit -m "Add my awesome feature"`
5. **Push**: `git push origin feature/my-awesome-feature`
6. **Pull Request**: Otwórz PR na GitHub

### Commit messages

Używamy **imperatywny styl**:

```
Good:   "Add dark theme support"
Bad:    "Added dark theme" lub "Adds dark theme"

Good:   "Fix timer not stopping on break end"
Bad:    "Fixed bug" lub "Bug fix"
```

Format:
```
<type>: <description>

<optional body>

Closes #<issue-number> (if applicable)
```

Typy: `feat`, `fix`, `refactor`, `docs`, `style`, `test`, `chore`

## 🐛 Znalazłeś bug?

1. **Check Issues** - może już jest zgłoszony
2. **Otwórz Issue** z:
   - Opisem problemu
   - Krokami do reprodukcji
   - Spodziewanym vs aktualnym zachowaniem
   - System info (OS, Qt version, etc.)

Dobry bug report:
```
Title: Timer doesn't pause when window loses focus

Steps:
1. Start timer
2. Click outside window
3. Wait 10 seconds
4. Click back to window

Expected: Timer is paused
Actual: Timer continued counting

Environment: 
- OS: Arch Linux
- Qt: 6.12
- Build: ./bin/build
```

## 💡 Feature requests?

1. **Otwórz Discussion** lub Issue
2. Opisz use case
3. Jakie by były korzyści?

Dobry feature request:
```
Title: Add preset configurations for different work styles

Use case: Developers often use different Pomodoro times
- Traditional: 25/5
- Short focus: 15/3
- Deep work: 50/10

Suggestion: "Preset" dropdown w Settings z pre-made opcjami
```

## 👨‍💻 Kod contributions

### Code style

**C++:**
```cpp
// Class names: PascalCase
class PomodoroModel : public DashboardModel {
    
// Methods: camelCase
void startStop();
void resetTimer();

// Members: m_camelCase (z m_ prefix)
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

- Dodaj dokumentację dla publicznych funkcji
- Użyj Qt documentation style:

```cpp
/**
 * Starts the Pomodoro timer.
 * 
 * \note This will transition state from "idle" to "working"
 * \see stopTimer()
 */
void startTimer();
```

## 🧪 Testing

Przed PR upewnij się że:

```bash
# Build succeeds
./bin/build

# No warnings
./bin/build 2>&1 | grep -i warning

# Tests pass
./bin/test
```

## 📚 Documentation

Jądze zmieniasz behavior, update:
- README.md (jeśli feature)
- CONTRIBUTING.md (jeśli workflow)
- Inline code comments (złożone logiki)

Nie dokumentuj "co robi ten kod" (to widać z kodu) - dokumentuj "dlaczego tak jest".

```cpp
// BAD
// Set timer to 1500 seconds
int timerDuration = 1500;

// GOOD
// Use 25 minutes (standard Pomodoro) instead of customizable time
// for first-time users to ensure good UX
int timerDuration = 25 * 60;
```

## 🔄 PR Review process

1. **GitHub Actions** będzie checować:
   - Build succeeds
   - Tests pass
   - No obvious issues

2. **Maintainer review**:
   - Code quality
   - Design alignment
   - Documentation

3. **Feedback loop**:
   - Requests for changes
   - Suggestions
   - Questions

4. **Merge** gdy wszystko jest OK!

## 🎓 Porada od doświadczonego

> Małe PRy są lepsze niż duże. Mój największy PR to 500 linii i zajął 2 tygodnie na review. Teraz robi się je na <100 linii.

## ❓ Pytania?

- 💬 **GitHub Discussions** - best dla pytań
- 📧 **Email** - jarohull@gmail.com
- 🐛 **GitHub Issues** - bugs i features

---

## Code of Conduct

- Bądź grzeczny
- Szanuj innych
- Błędy się zdarzają - to jest OK
- Naucz się od innych

---

**Happy contributing! 🍅**
