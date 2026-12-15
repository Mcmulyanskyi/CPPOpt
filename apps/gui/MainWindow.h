/** @file MainWindow.h
 * @brief Главное окно: связывает панель параметров, ядро поиска и поле графика.
 */
#pragma once

#include <QMainWindow>

/** @brief Главное окно: связывает панель параметров, ядро поиска и поле графика. */
class MainWindow : public QMainWindow {
public:
    /** @brief Создаёт главное окно и связывает действия панели с графиком. */
    explicit MainWindow(QWidget* parent = nullptr);
};
