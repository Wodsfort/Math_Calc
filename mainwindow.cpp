#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <cmath>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget(this);

    geoCombo = new QComboBox(this);
    geoCombo->addItems({
        "1: C = 2*PI*R",
        "2: S = PI*R²",
        "3: S = ½*d",
        "4: S = ((a+b)/2)*h",
        "5: S = ½a*h",
        "6: S = √p(p-a)(p-b)(p-c)",
        "7: a→| = √x²+y²",
        "8: d = √(x2-x1)²+(y2-y1)²",
        "9: p = (a+b+c)/2"
    });

    algCombo = new QComboBox(this);
    algCombo->addItems({
        "1: D = b²-4*a*c",
        "2: x1 = (-b+√D)/(2*a)",
        "3: x2 = (-b-√D)/(2*a)",
        "4: an = a1+d(n-1)",
        "5: Sn = ((a1+an)/2)*n",
        "6: Sn = ((2a1+d(n-1))/2)*n",
        "7: bn = b1*q^(n-1)",
        "8: Sn = (b1(q^(n)-1))/(q-1)",
        "9: S = b1/(1-q)"
    });

    QWidget *geoPage = new QWidget();
    QVBoxLayout *geoLayout = new QVBoxLayout(geoPage);
    geoLayout->addWidget(new QLabel("Choose a geometric formula:", this));
    geoLayout->addWidget(geoCombo);

    QWidget *algPage = new QWidget();
    QVBoxLayout *algLayout = new QVBoxLayout(algPage);
    algLayout->addWidget(new QLabel("Choose the algebraic formula:", this));
    algLayout->addWidget(algCombo);

    tabWidget->addTab(geoPage, "Geometry");
    tabWidget->addTab(algPage, "Algebra");

    QFormLayout *formLayout = new QFormLayout();
    for (int i = 0; i < 4; ++i) {
        labels[i] = new QLabel(this);
        inputs[i] = new QLineEdit(this);
        formLayout->addRow(labels[i], inputs[i]);
    }

    calcButton = new QPushButton("Calculate", this);
    resultLabel = new QLabel("Result: ", this);
    resultLabel->setStyleSheet("font-weight: bold; font-size: 14px; margin-top: 10px;");

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addWidget(tabWidget);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(calcButton);
    mainLayout->addWidget(resultLabel);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    connect(tabWidget, &QTabWidget::currentChanged, this, &MainWindow::updateInputs);
    connect(geoCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateInputs);
    connect(algCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::updateInputs);
    connect(calcButton, &QPushButton::clicked, this, &MainWindow::onCalculate);

    updateInputs();
}

MainWindow::~MainWindow() {}

void MainWindow::setupInput(int index, const QString &text) {
    if (index >= 0 && index < 4) {
        labels[index]->setText(text);
        labels[index]->show();
        inputs[index]->show();
    }
}

void MainWindow::updateInputs() {
    for (int i = 0; i < 4; ++i) {
        labels[i]->hide();
        inputs[i]->hide();
        inputs[i]->clear();
    }
    resultLabel->setText("Result: ");

    int tab = tabWidget->currentIndex();
    if (tab == 0) {
        int formula = geoCombo->currentIndex();
        switch (formula) {
        case 0:
        case 1:
            setupInput(0, "Radius (R):"); break;
        case 2:
            setupInput(0, "Diagonal (d):"); break;
        case 3:
            setupInput(0, "Side a:");
            setupInput(1, "Side b:");
            setupInput(2, "Height h:");
            break;
        case 4:
            setupInput(0, "Side a:");
            setupInput(1, "Height h:");
            break;
        case 5:
        case 8:
            setupInput(0, "Side a:");
            setupInput(1, "Side b:");
            setupInput(2, "Side c:");
            break;
        case 6:
            setupInput(0, "Coordinate x:");
            setupInput(1, "Coordinate y:");
            break;
        case 7:
            setupInput(0, "Coordinate x1:");
            setupInput(1, "Coordinate y1:");
            setupInput(2, "Coordinate x2:");
            setupInput(3, "Coordinate y2:");
            break;
        }
    } else {
        int formula = algCombo->currentIndex();
        switch (formula) {
        case 0:
            setupInput(0, "Coefficient a:");
            setupInput(1, "Coefficient b:");
            setupInput(2, "Coefficient c:");
            break;
        case 1:
        case 2:
            setupInput(0, "Coefficient a:");
            setupInput(1, "Coefficient b:");
            setupInput(2, "Discriminant D:");
            break;
        case 3:
        case 5:
            setupInput(0, "First term a1:");
            setupInput(1, "Difference d:");
            setupInput(2, "Index n:");
            break;
        case 4:
            setupInput(0, "First term a1:");
            setupInput(1, "nth term an:");
            setupInput(2, "Index n:");
            break;
        case 6:
        case 7:
            setupInput(0, "First term b1:");
            setupInput(1, "Ratio q:");
            setupInput(2, "Index n:");
            break;
        case 8:
            setupInput(0, "First term b1:");
            setupInput(1, "Ratio q:");
            break;
        }
    }
}

void MainWindow::onCalculate() {
    const double PI = 3.14;
    int tab = tabWidget->currentIndex();

    double v1 = inputs[0]->text().toDouble();
    double v2 = inputs[1]->text().toDouble();
    double v3 = inputs[2]->text().toDouble();
    double v4 = inputs[3]->text().toDouble();

    double result = 0;
    bool hasError = false;
    QString errorMsg = "";

    if (tab == 0) {
        int formula = geoCombo->currentIndex();
        switch (formula) {
        case 0: result = 2 * PI * v1; break;
        case 1: result = PI * (v1 * v1); break;
        case 2: result = v1 / 2.0; break;
        case 3: result = ((v1 + v2) / 2.0) * v3; break;
        case 4: result = (v1 / 2.0) * v2; break;
        case 5: {
            double p = (v1 + v2 + v3) / 2.0;
            double val = p * (p - v1) * (p - v2) * (p - v3);
            if (val < 0) { hasError = true; errorMsg = "Error: expression under root < 0!"; }
            else result = std::sqrt(val);
            break;
        }
        case 6: result = std::sqrt(v1 * v1 + v2 * v2); break;
        case 7: result = std::sqrt(std::pow(v3 - v1, 2) + std::pow(v4 - v2, 2)); break;
        case 8: result = (v1 + v2 + v3) / 2.0; break;
        }
    } else {
        int formula = algCombo->currentIndex();
        switch (formula) {
        case 0: result = v2 * v2 - 4 * v1 * v3; break;
        case 1:
            if (v3 < 0) { hasError = true; errorMsg = "Error: D < 0, no real roots!"; }
            else if (v1 == 0) { hasError = true; errorMsg = "Error: division by zero (a = 0)!"; }
            else result = (-v2 + std::sqrt(v3)) / (2 * v1);
            break;
        case 2:
            if (v3 < 0) { hasError = true; errorMsg = "Error: D < 0, no real roots!"; }
            else if (v1 == 0) { hasError = true; errorMsg = "Error: division by zero (a = 0)!"; }
            else result = (-v2 - std::sqrt(v3)) / (2 * v1);
            break;
        case 3: result = v1 + v2 * (v3 - 1); break;
        case 4: result = ((v1 + v2) / 2.0) * v3; break;
        case 5: result = ((2 * v1 + v2 * (v3 - 1)) / 2.0) * v3; break;
        case 6: result = v1 * std::pow(v2, v3 - 1); break;
        case 7:
            if (v2 == 1) { hasError = true; errorMsg = "Error: q cannot be 1!"; }
            else result = (v1 * (std::pow(v2, v3) - 1)) / (v2 - 1);
            break;
        case 8:
            if (std::abs(v2) >= 1) { hasError = true; errorMsg = "Error: |q| must be < 1!"; }
            else result = v1 / (1.0 - v2);
            break;
        }
    }

    if (hasError) {
        resultLabel->setText("<font color='red'>" + errorMsg + "</font>");
    } else {
        resultLabel->setText("Result: " + QString::number(result, 'f', 2));
    }
}