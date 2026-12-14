# QMiniMap

[![Build](https://github.com/overlapped/QMiniMap/actions/workflows/build.yml/badge.svg)](https://github.com/overlapped/QMiniMap/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

Миникарта (mini-map / overview map) для Qt-приложений на базе `QGraphicsView`:
маленькое окно в углу сцены с миниатюрой содержимого и рамкой текущего вьюпорта.

## Возможности

- Миниатюра всей сцены `QGraphicsScene` в маленьком виджете.
- Рамка, показывающая текущий видимый фрагмент основной карты.
- **Двусторонняя синхронизация:** перемещение/зум основной карты двигает рамку;
  перетаскивание/ресайз рамки на миникарте меняет вид основной карты.
- Контекстное меню с предустановками зума (50%–800%), Fit, Center и Reset.
- Автоматическое позиционирование в углу (`TopLeft`/`TopRight`/`BottomLeft`/`BottomRight`).
- QSS-стилизация через `Q_PROPERTY` (цвет и толщина рамки, фон, tolerance).
- Поддержка Qt 5 и Qt 6.
- C++17, CMake.

## Требования

- CMake ≥ 3.16
- Qt 5.15+ или Qt 6.x (модуль `Widgets`)
- Компилятор с поддержкой C++17

## Сборка и установка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix /usr/local
```

## Сборка через пресеты

Сборка с помощью CMakePresets.json:

```bash
cmake --preset debug          # configure и build в папку build/debug
cmake --preset release      # configure и build в папку build/release
cmake --preset relwithdebinfo  # configure и build в папку build/relwithdebinfo
cmake --build --preset build-debug   # build с preset debug
cmake --build --preset build-release # build с preset release
```
## API Reference

Краткий список публичных методов и свойств:

| Метод / Свойство | Описание |
|------------------|----------|
| `setSourceView(QGraphicsView* view)` | Устанавливает источник карты для миниатюрирования |
| `sourceView() const` | Возвращает указатель на источник (или nullptr) |
| `setLocation(Location loc)` | Позиционирование в углу: TopLeft, TopRight, BottomLeft, BottomRight |
| `location() const` | Возвращает текущее расположение |
| `setMargin(int margin)` | Установка отступа от краев родительского виджета |
| `margin() const` | Возвращает текущий отступ в пикселях |
| `frameColor` | Цвет рамки (QSS: `qproperty-frameColor`) |
| `setFrameColor(const QColor&)` | Устанавливает цвет рамки |
| `frameFillColor` | Цвет заливки рамки (QSS: `qproperty-frameFillColor`) |
| `setFrameFillColor(const QColor&)` | Устанавливает цвет заливки |
| `frameWidth` | Ширина рамки в пикселях (QSS: `qproperty-frameWidth`) |
| `setFrameWidth(int)` | Устанавливает ширину рамки |
| `mapBackground` | Фон карты (QSS: `qproperty-mapBackground`) |
| `setMapBackground(const QColor&)` | Устанавливает цвет фона |
| `hitTestTolerance` | Допуск по пикселям для обнаружения краёв при ресайзе (QSS: `qproperty-hitTestTolerance`) |
| `setHitTestTolerance(int)` | Устанавливает tolerance (>= 1) |
| `contextMenuEvent` | Контекстное меню: Zoom 50/100/200/400/800%, Fit, Center, Reset |

## QSS Styling

Все `Q_PROPERTY` можно переопределять через стилиheet виджета:

```css
QMiniMapView {
  qproperty-frameColor: red;
  qproperty-frameWidth: 3;
  qproperty-frameFillColor: rgba(0,0,0,30);
  qproperty-mapBackground: rgba(30,30,30,180);
  qproperty-hitTestTolerance: 6;
}
```

Поддерживаемые свойства:

| Q_PROPERTY | QSS-представление | По умолчанию |
|-----------|-------------------|-------------|
| `frameColor` | `qproperty-frameColor: color;` | `rgba(255,255,255,200)` |
| `frameFillColor` | `qproperty-frameFillColor: color;` | `rgba(255,255,255,30)` |
| `frameWidth` | `qproperty-frameWidth: int;` | `2` |
| `mapBackground` | `qproperty-mapBackground: color;` | `rgba(30,30,30,180)` |
| `hitTestTolerance` | `qproperty-hitTestTolerance: int;` | `6` |

## Пример использования

```cpp
#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMiniMap/QMiniMapView.h>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QGraphicsScene scene;
    scene.setSceneRect(0, 0, 1200, 900);
    scene.addRect(100, 100, 400, 300, QPen(Qt::red, 4), QBrush(Qt::yellow));

    QWidget window;
    QGraphicsView mainView(&window);
    mainView.setScene(&scene);
    mainView.setRenderHint(QPainter::Antialiasing);

    QMiniMapView miniMap(&window);
    miniMap.setSourceView(&mainView);
    miniMap.setLocation(QMiniMapView::Location::TopRight);
    miniMap.setMargin(8);

    window.resize(800, 600);
    window.show();

    return app.exec();
}
```

## Roadmap

Планируемые возможности для будущих версий:

1. **QMiniMapSource** — абстракция для `QAbstractScrollArea` (QTableView, QTreeView),
   чтобы миникарта работала не только с `QGraphicsView`.
2. **Анимации** — плавные переходы при зуме и перемещении рамки.
3. **Windows/macOS CI** — добавление CI-покроя на все платформы.
4. **Unit-тесты** — покрытие логики ресайза, зума и позиционирования.
5. **Touch support** — поддержка мультитача для скролла и зума мини-карты.

## Лицензия

MIT — см. файл `LICENSE` для деталей.