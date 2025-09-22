#include "widget.h"
#include "ui_widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setFixedSize(width(), height());
    setWindowTitle(" Nguyen Trung Kien 20215718 ");

    // Danh sách cổng COM
    QList<QSerialPortInfo> ports = info.availablePorts();
    QList<QString> stringPorts;
    for (const QSerialPortInfo &port : ports) {
        stringPorts.append(port.portName());
    }
    ui->comboBox->addItems(stringPorts);

    // Baud rate
    QList<qint32> baudRates = info.standardBaudRates();
    QList<QString> stringBaudRates;
    for (qint32 rate : baudRates) {
        stringBaudRates.append(QString::number(rate));
    }
    ui->comboBox_2->addItems(stringBaudRates);
    ui->comboBox_2->setCurrentText("9600");

    // Stop bits
    ui->comboBox_4->addItem("1 Bit");
    ui->comboBox_4->addItem("1.5 Bits");
    ui->comboBox_4->addItem("2 Bits");
    ui->comboBox_4->setCurrentIndex(0);

    // Parity
    ui->comboBox_3->addItem("No Parity");
    ui->comboBox_3->addItem("Even Parity");
    ui->comboBox_3->addItem("Odd Parity");
    ui->comboBox_3->addItem("Mark Parity");
    ui->comboBox_3->addItem("Space Parity");
    ui->comboBox_3->setCurrentIndex(0);

    // Kết nối các nút với slot
    connect(ui->pushButton_LED, &QPushButton::clicked, this, &Widget::onLED1Clicked);
    connect(ui->pushButton_LED_2, &QPushButton::clicked, this, &Widget::onLED2Clicked);
}

Widget::~Widget()
{
    if (serialPort.isOpen()) serialPort.close();
    delete ui;
}

void Widget::on_pushButton_2_clicked()
{
    QString portName = ui->comboBox->currentText();
    int baudRate = ui->comboBox_2->currentText().toInt();

    if (serialPort.isOpen())
        serialPort.close();

    serialPort.setPortName(portName);
    serialPort.setBaudRate(baudRate);
    serialPort.setDataBits(QSerialPort::Data8);
    serialPort.setParity(QSerialPort::NoParity);
    serialPort.setStopBits(QSerialPort::OneStop);
    serialPort.setFlowControl(QSerialPort::NoFlowControl);

    if (serialPort.open(QIODevice::ReadWrite)) {
        qDebug() << "Connected to" << portName;
    } else {
        qDebug() << "Failed to connect!";
    }
}

void Widget::onLED1Clicked()
{
    led1On = !led1On;
    if (led1On) {
        ui->pushButton_LED->setText("LED 1 ON");
        ui->pushButton_LED->setStyleSheet("background-color: green; color: white;");
        serialPort.write("LED1_ON\n");
    } else {
        ui->pushButton_LED->setText("TURN ON LED 1");
        ui->pushButton_LED->setStyleSheet("background-color: red ; color: white;");
        serialPort.write("LED1_OFF\n");
    }
}

void Widget::onLED2Clicked()
{
    led2On = !led2On;
    if (led2On) {
        ui->pushButton_LED_2->setText("LED 2 ON");
        ui->pushButton_LED_2->setStyleSheet("background-color: green; color: white;");
        serialPort.write("LED2_ON\n");
    } else {
        ui->pushButton_LED_2->setText("TURN ON LED 2");
        ui->pushButton_LED_2->setStyleSheet("background-color: red ; color: white;");
        serialPort.write("LED2_OFF\n");
    }
}
