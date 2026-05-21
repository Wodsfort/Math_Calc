#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateInputs(); // Оновлює видимість та назви полів введення
    void onCalculate();  // Виконує розрахунки при натисканні кнопки

private:
    QTabWidget *tabWidget;
    QComboBox *geoCombo;
    QComboBox *algCombo;

    QLabel *labels[4];    // Масив міток для назв полів
    QLineEdit *inputs[4]; // Масив полів введення

    QPushButton *calcButton;
    QLabel *resultLabel;

    void setupInput(int index, const QString &text);
};

#endif // MAINWINDOW_H