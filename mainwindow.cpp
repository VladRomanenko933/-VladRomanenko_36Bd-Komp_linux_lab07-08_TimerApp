#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateTimer);

    soundEffect = new QSoundEffect(this);
    soundEffect->setSource(QUrl::fromLocalFile("/usr/share/sounds/alsa/Front_Center.wav"));
    soundEffect->setVolume(1.0f);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnStart_clicked()
{
    if (!timer->isActive()) {
        if (ui->lcdDisplay->value() == 0) {
            remainingTime = ui->spinBoxTime->value();
        } else {
            if (remainingTime <= 0) remainingTime = ui->spinBoxTime->value();
        }

        ui->lcdDisplay->display(remainingTime);
        timer->start(1000);
    }
}

void MainWindow::on_btnStop_clicked()
{
    timer->stop();
}

void MainWindow::on_btnRestart_clicked()
{
    timer->stop();
    remainingTime = ui->spinBoxTime->value();
    ui->lcdDisplay->display(remainingTime);
    timer->start(1000);
}

void MainWindow::updateTimer()
{
    remainingTime--;
    ui->lcdDisplay->display(remainingTime);

    if (remainingTime <= 0) {
        timer->stop();

        soundEffect->play();

        QMessageBox::information(this, "Час вийшов", "Відлік завершено!");
    }
}
