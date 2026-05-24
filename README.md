# GraphVisualizer

Настольное приложение на C++ для построения и визуализации графов по матрице смежности.

## Возможности

- Малые графы (`1..10` вершин): редактирование матрицы смежности через таблицу с флажками.
- Большие графы (`11..100` вершин): загрузка матрицы из текстового файла.
- Поддержка ориентированных и неориентированных графов.
- Поддержка петель.
- Автоматическая генерация имен вершин: `A..Z`, затем `A\`..Z\`` и так далее.
- Предпросмотр графа в окне приложения.
- Экспорт результата в SVG.

## Структура проекта

- `src/` — файлы реализации и `main.cpp`
- `include/` — публичные заголовочные файлы
- `CMakeLists.txt` — конфигурация сборки проекта

## Формат входного файла

Для больших графов используется текстовый файл с `N` строками и `N` столбцами, содержащий только значения `0` и `1`.

Пример для `N = 4`:

```text
0 1 0 1
1 0 1 0
0 1 1 0
1 0 0 0
```

## Сборка

Требования:

- CMake 3.16+
- Компилятор C++17
- Qt 6 Widgets
- Для Windows рекомендуется MSVC 2022 и `C:\Qt\6.8.2\msvc2022_64`

Команды сборки:

```powershell
cmake -S . -B build
cmake --build build
```

Проект собирается в отдельной директории `build/` (out-of-source build).

## Тестирование

Тесты находятся в каталоге `tests/` и собираются в `build/tests`. Набор включает unit-тесты классов и отдельные сценарные мини-программы.

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
Запустить конкретный сценарий напрямую:
```powershell
.\build\tests\Debug\ScenarioSmallUndirected.exe
.\build\tests\Debug\ScenarioDirectedExport.exe
.\build\tests\Debug\ScenarioFileMatrix.exe
.\build\tests\Debug\ScenarioInvalidFile.exe
.\build\tests\Debug\ScenarioLargeGraph.
```
Список реализованных сценариев описан в `tests/TEST_SCENARIOS.md`.

## Запуск

Для текущей сборки через Visual Studio/MSVC исполняемый файл создается в подпапке `Debug`:

```powershell
cd build\Debug
.\GraphVisualizer.exe
```

Если при запуске отсутствуют Qt-библиотеки, их можно автоматически скопировать рядом с исполняемым файлом командой:

```powershell
C:\Qt\6.8.2\msvc2022_64\bin\windeployqt.exe build\Debug\GraphVisualizer.exe
```

Приложение также поддерживает консольный режим экспорта SVG без запуска графического интерфейса:

```powershell
.\build\Debug\GraphVisualizer.exe --render test_graph_11.txt --size 11 --output graph_from_cli.svg
```

Параметры консольного режима:

- `--render <file>` — путь к файлу с матрицей смежности;
- `--size <N>` — ожидаемый размер матрицы;
- `--output <file.svg>` — путь для сохранения SVG;
- `--directed` или `--undirected` — принудительный выбор типа графа. Если параметр не указан, тип определяется автоматически.

## Docker

Для проекта подготовлен многостадийный `Dockerfile`. На первой стадии устанавливаются зависимости Linux, выполняются сборка и запуск тестов через CTest. На второй стадии в образ копируется только установленное приложение, без временной директории сборки.

Сборка образа:

```powershell
docker build -t graphvisualizer:latest .
```

Запуск контейнера с примером по умолчанию:

```powershell
docker run --rm graphvisualizer:latest
```

Запуск с передачей аргументов командной строки и сохранением SVG в текущий каталог:

```powershell
docker run --rm -v "${PWD}:/work" graphvisualizer:latest --render /work/test_graph_11.txt --size 11 --output /work/graph_from_docker.svg
```

### Запуск GUI из контейнера

Так как приложение использует Qt Widgets, графический интерфейс можно вывести из контейнера через внешний X-сервер.

Для Windows удобно использовать VcXsrv:

1. Установите и запустите VcXsrv.
2. В `XLaunch` выберите `Multiple windows`.
3. Выберите `Start no client`.
4. Включите `Disable access control`.
5. Разрешите VcXsrv доступ в firewall, если Windows спросит.

После этого запустите контейнер:

```powershell
docker run --rm -e DISPLAY=host.docker.internal:0.0 -e QT_QPA_PLATFORM=xcb graphvisualizer:latest -platform xcb
```

Для Linux/X11:

```bash
xhost +local:docker
docker run --rm -e DISPLAY=$DISPLAY -v /tmp/.X11-unix:/tmp/.X11-unix graphvisualizer:latest -platform xcb
```

## Пример использования

1. Запустите приложение.
2. Укажите количество вершин.
3. Для графа размером от `1` до `10` заполните матрицу смежности через таблицу.
4. Для графа размером более `10` выберите текстовый файл с матрицей.
5. Нажмите `Visualize`.
6. При необходимости нажмите `Export SVG` для сохранения результата.

## Использованные сторонние библиотеки

- Qt 6 Widgets
- Catch2-style test runner для unit-тестов
