# QMiniMap

[![Build](https://github.com/overlapped/QMiniMap/actions/workflows/build.yml/badge.svg)](https://github.com/overlapped/QMiniMap/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

Миникарта (mini-map / overview map) для Qt-приложений на базе `QGraphicsView`:
маленькое окно в углу сцены с миниатюрой содержимого и рамкой текущего вьюпорта.

![QMiniMap screenshot](docs/screenshot.png)

## Возможности

- Миниатюра всей сцены `QGraphicsScene` в маленьком виджете.
- Рамка, показывающая текущий видимый фрагмент основной карты.
- **Двусторонняя синхронизация:** перемещение/зум основной карты двигает рамку; перетаскивание/ресайз рамки на миникарте меняет вид основной карты.
- Контекстное меню с предустановками зума (50%–800%), Fit, Center и Reset.
- Автоматическое позиционирование в углу (`TopLeft`/`TopRight`/`BottomLeft`/`BottomRight`).
- QSS-стилизация через `Q_PROPERTY` (цвет и толщина рамки, фон).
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
