# CPPOpt

Семестровый проект по оптимизации на C++.

Реализованы ускоренный градиентный метод Нестерова с проекцией на область
и случайный поиск с генерацией из всей области и локального шара.

## Сборка и запуск

Требуется компилятор с поддержкой C++11. Пример для GCC и PowerShell:

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic -Iinclude apps/console/main.cpp src/*.cpp -o optimizer.exe
.\optimizer.exe
```

Проверки:

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic -Iinclude optimizer_checks.cpp src/*.cpp -o optimizer_checks.exe
.\optimizer_checks.exe
```

## Текущий пример

Трёхмерная квадратичная функция с недиагональной симметричной положительно
определённой матрицей. Минимум: `(1, 1, 1)`, значение: `-6.5`.
Параметры выбираются в консольном меню или панели графической программы.
Шаг метода фиксирован на протяжении запуска и требует подбора.

Второй пример — невыпуклая функция `x² + 4xy + y²` на квадрате `[-1,1]²`.
Её минимумы: `(1,-1)` и `(-1,1)`, значение `-2`.

## Структура проекта

- `include/` — объявления классов и интерфейсов, каждый в своём `.h`.
- `src/` — реализации методов в соответствующих `.cpp`.
- `apps/console/` — консольное меню, вывод результатов и настройки сборки консоли.
- `apps/gui/` — приложение Qt Widgets и проверки графического интерфейса.
- `optimizer_checks.cpp` — проверки общего ядра без подключения `main.cpp`.
- `CMakeLists.txt` — библиотека `optimization_core`, выбор приложений и проверки.

Математические объекты: `Point`, `Matrix`. Области: `AbstractArea`, `RectArea`,
`BallArea`. Функции: `AbstractFunction`, `QuadraticFunction`. Методы:
`AbstractOptimizer`, `NesterovAG`, `StochasticOptimizer`. Критерии наследуются
от `AbstractStopCriterion`. `State` содержит состояние поиска,
`OptimizationResult` — результат и траекторию.

Ядро не зависит от консольного или графического интерфейса. Обе программы
подключают `optimization_core`; график использует траекторию из `OptimizationResult`.

У каждого приложения есть свой `main.cpp` и `CMakeLists.txt`. Корневой CMake
позволяет собрать консоль, графику или обе программы, используя параметры
`CPPOPT_BUILD_CONSOLE` (по умолчанию `ON`) и `CPPOPT_BUILD_GUI` (по умолчанию `OFF`).

Сборка через CMake для MinGW (GCC):

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
ctest --test-dir build --output-on-failure
.\build\optimizer.exe
```

## Qt Widgets: первый запуск

В `apps/gui/` находится окно с картой функции, изолиниями, траекторией
и панелью параметров. Для консольной сборки Qt не требуется:
опция `CPPOPT_BUILD_GUI` по умолчанию выключена.

Проверенный вариант для Windows — MSYS2 UCRT64, установленный в `C:\msys64`.
В терминале MSYS2 UCRT64 установите зависимости:

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

Затем из папки проекта в PowerShell:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cmake -S . -B build/qt-ucrt -G Ninja -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64 -DCPPOPT_BUILD_GUI=ON
cmake --build build/qt-ucrt
ctest --test-dir build/qt-ucrt --output-on-failure
.\build\qt-ucrt\apps\gui\optimizer_gui.exe
```

Консольная программа: `.\build\qt-ucrt\optimizer.exe`.
Исполняемые файлы и каталог сборки исключены из Git через `.gitignore`.
Для запуска GUI без установленного Qt потребуется отдельный архив с DLL и плагинами.

### Независимая сборка приложений

С тем же комплектом MSYS2 UCRT64 можно использовать отдельные каталоги сборки:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cmake -S . -B build/console -G Ninja -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCPPOPT_BUILD_CONSOLE=ON -DCPPOPT_BUILD_GUI=OFF
cmake --build build/console
.\build\console\optimizer.exe
```

```powershell
cmake -S . -B build/gui -G Ninja -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64 -DCPPOPT_BUILD_CONSOLE=OFF -DCPPOPT_BUILD_GUI=ON
cmake --build build/gui
.\build\gui\apps\gui\optimizer_gui.exe
```

Альтернативный вариант установки:

Установите Qt 6 для Desktop MinGW вместе с соответствующим компилятором MinGW,
Qt Creator, CMake и Ninja через Qt Online Installer. Комплект Qt и компилятор
должны соответствовать друг другу; для GUI не используйте старый TDM-GCC.

Первый запуск проще выполнить в Qt Creator:

1. Откройте корневой `CMakeLists.txt` как проект.
2. Выберите установленный комплект Desktop Qt MinGW и новый каталог сборки.
3. В параметрах CMake добавьте `CPPOPT_BUILD_GUI` типа Boolean со значением `ON`.
4. Соберите проект, выберите цель запуска `optimizer_gui` и запустите её.

Тот же проект можно собирать в VS Code через CMake Tools, указав комплект Qt,
его компилятор и путь к Qt. Qt Creator используется только как среда разработки;
исходники остаются обычным CMake-проектом.

## Документация Doxygen

Готовая HTML-документация хранится в `docs/html/`. После скачивания репозитория
откройте `docs/html/index.html` в браузере.

Для обновления документации установите Doxygen и запустите из корня проекта:

```powershell
doxygen Doxyfile
```

Если Doxygen отсутствует в PATH, но установлен стандартным установщиком Windows:

```powershell
& "C:\Program Files\doxygen\bin\doxygen.exe" Doxyfile
```

В справочнике описаны архитектура,
алгоритмы, интерфейсы, параметры запуска и классы графического приложения.
Комментарии и руководство написаны по-русски; служебные элементы Doxygen — по-английски.
Graphviz и LaTeX не требуются. После изменения документации необходимо
обновить HTML-файлы в `docs/html/`.

Если Doxygen доступен при настройке CMake, также создаётся цель `docs`:

```powershell
cmake -S . -B build/qt-ucrt
cmake --build build/qt-ucrt --target docs
```

Генерация завершается ошибкой при предупреждениях о документации. Сборка
самих программ не требует установленного Doxygen.
