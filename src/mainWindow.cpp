#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->TestButton, &QPushButton::clicked, this, &MainWindow::on_TestButton_Clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_TestButton_Clicked()
{
    qDebug() << "Test button clicked";
}


