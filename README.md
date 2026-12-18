# 444.1 hz

**444.1 hz** — заготовка полифонического синтезатора с характером Serum: два осциллятора, суб‑осциллятор, ADSR, фильтр, delay, простой reverb и встроенный браузер заводских пресетов. Целевые форматы — VST3 и CLAP для Windows.

В репозитории сейчас находится независимое DSP‑ядро без сторонних библиотек. `4441hz_demo` рендерит короткий WAV‑пример, чтобы проверить звук до подключения плагинного формата.

## Заводские пресеты

В комплект включены оригинальные пресеты:

- Glass Memory — атмосферный стеклянный pad
- Soft Signal — мягкий key/pluck
- Night Current — суб‑бас
- Slow Bloom — медленно раскрывающийся pad
- Pixel Rain — короткий digital pluck
- Zero Gravity — воздушный lead

Они созданы с нуля и не содержат сэмплов, MIDI или пресетов из альбома `444.1 hz` Wysa. Для публикации материалов, непосредственно связанных с альбомом, потребуется разрешение правообладателя.

## Структура

```text
src/SynthEngine.h/.cpp  — realtime-safe базовое DSP-ядро
src/Presets.h/.cpp      — встроенные пресеты
src/main.cpp            — минимальный WAV-рендерер
src/PluginProcessor.*   — JUCE-процессор, MIDI и сохранение состояния
src/PluginEditor.*      — базовый интерфейс и выбор пресета
CMakeLists.txt          — сборка ядра, демо, VST3 и CLAP
```

## Следующий этап

Для сборки плагина на Windows нужен Git, CMake и Visual Studio 2022 с workload «Desktop development with C++»:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
```

На первом запуске CMake скачает JUCE и `clap-juce-extensions`. После сборки VST3 будет скопирован в стандартную папку плагинов JUCE; CLAP появится в каталоге сборки.

Для быстрой сборки можно запустить `Build-VST3.ps1` из PowerShell. Основной формат проекта — VST3; CLAP собирается параллельно отдельной целью.

### Установка в FL Studio

1. Установить Visual Studio 2022 с компонентом «Desktop development with C++» и CMake.
2. Запустить `Build-And-Install-VST3.ps1` через PowerShell.
3. В FL Studio открыть `Options → Manage plugins`.
4. Нажать `Find installed plugins` или добавить папку `C:\Program Files\Common Files\VST3` в Plugin search paths.
5. Найти `444.1 hz` в списке инструментов.

Можно просто дважды нажать `Build-And-Install-VST3.bat` — он запускает сборку и установку автоматически.

Для переноса на другой Windows‑компьютер запусти `Package-VST3.ps1`. Он создаст `dist\444.1-hz-vst3.zip`; распакованный файл `.vst3` можно скопировать в `C:\Program Files\Common Files\VST3`.

### Сборка без Visual Studio на своём компьютере

В проекте есть GitHub Actions workflow `.github/workflows/build-windows-vst3.yml`. Загрузи проект в GitHub, открой вкладку **Actions**, выбери **Build 444.1 hz VST3**, нажми **Run workflow**, а после завершения скачай artifact `4441hz-vst3`. Внутри будет готовый ZIP с VST3.

Следующим этапом можно добавить wavetable‑импорт, сохранение пользовательских пресетов, полноценный preset browser, oversampling и полифонический glide.

Сейчас проект намеренно не содержит проприетарный код Serum и не копирует его интерфейс.

