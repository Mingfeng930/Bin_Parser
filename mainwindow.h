/*
 * Bin_Parser - Serial binary packet parser and sender
 * Copyright (C) 2026 Bin_Parser Authors
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation, either version 3 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QVector>
#include <QFile>
#include <QByteArray>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QSpinBox>
#include <QPushButton>
#include <QSettings>
#include <QCloseEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onSelectFile();
    void onUnpack();
    void onSendSingle();
    void onSendBatch();
    void onSendCurrent();
    void onRefreshSerial();
    void onConnectSerial();
    void onSerialReadyRead();
    void onStopSend();
    void onResetSend();

private:
    void log(const QString &msg);
    quint32 calculateCRC32(const QByteArray &data);
    quint16 calculateCRC16(const QByteArray &data);
    void refreshSerialPorts();
    quint32 generateTaskID();
    bool sendNegotiationCommand();
    bool validateNegotiationACK(const QByteArray &response);
    bool sendDataPacket(bool isFirstSubPacket, int subIndex, quint32 packetSeq, const QByteArray &data, quint32 taskID, quint16 totalPacketSize);
    bool sendBothSubPackets(int packetIndex, const QByteArray &bigPacket);
    QByteArray waitForResponse(int timeoutMs);
    void loadSettings();
    void saveSettings();

    Ui::MainWindow *ui;
    QByteArray m_rxBuffer;
    int m_currentPacketIndex;
    QString m_selectedFile;
    QByteArray m_fileData;
    QVector<QByteArray> m_packets;
    quint32 m_totalCRC32;
    quint32 m_taskID;
    QSerialPort *m_serialPort;
    bool m_serialConnected;

    QSpinBox *m_spinInterPacketDelay;
    int m_interPacketDelayMs;
    QSpinBox *m_spinSubPacketDelay;
    int m_subPacketDelayMs;
    QSpinBox *m_spinQueryTimeout;
    int m_queryTimeoutMs;

    bool m_stopRequested;
    QPushButton *m_btnStopSend;
    QPushButton *m_btnReset;
    bool m_sendingInProgress;
};

#endif // MAINWINDOW_H
