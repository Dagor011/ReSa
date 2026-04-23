// settings_dialog.cpp

#include "settings_dialog.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QCheckBox>
#include<QApplication>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
 setWindowFlags(windowFlags() | Qt::FramelessWindowHint);

    // === ВЫБОР ЦВЕТА ===
    QLabel *colorLabel = new QLabel("Цвет линии:", this);
    colorCombo = new QComboBox(this); // Используем член класса
    colorCombo->addItem("Голубой", "#00FFFF");
    colorCombo->addItem("Красный", "#FF0000");
    colorCombo->addItem("Зелёный", "#00FF00");
    colorCombo->addItem("Жёлтый", "#FFFF00");
    colorCombo->addItem("Белый", "#FFFFFF");
    connect(colorCombo, SIGNAL(currentIndexChanged(int)), SLOT(onColorSelected(int)));

    // ===переключенеи флажков ===
    temperatureCheckbox = new QCheckBox("Отображать частоту", this); // Используем член класса
    temperatureCheckbox->setChecked(true); // Изначально включено
    connect(temperatureCheckbox, SIGNAL(toggled(bool)), SLOT(onTemperatureToggled(bool)));

    // === КОМПОНОВКА ===
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(colorLabel);
    mainLayout->addWidget(colorCombo);
    mainLayout->addWidget(temperatureCheckbox);

    QPushButton *okButton = new QPushButton("ОК", this);
    connect(okButton, &QPushButton::clicked, this, &SettingsDialog::accept);
    mainLayout->addWidget(okButton);

    // === ЗАКРЫТИЕ ПРИЛОЖЕНИЯ ===
    QPushButton *closeAppButton = new QPushButton("Закрыть приложение", this);
    connect(closeAppButton, &QPushButton::clicked, this, &SettingsDialog::closeApplication);
    mainLayout->addWidget(closeAppButton);

    setStyleSheet(R"(
        SettingsDialog {
            background-color: #2e2e2e;
            opacity:0.6;
            font-family: Arial;
            font-size: 12pt;
            color: white;
        }
        QCheckBox {
        color:#ffffff;
        }
        Qlabel{
            background-color: #0a0a0a;
            color: #77eded;

        }
QPushButton {
    background-color: #21535e;
    color: #77eded;
    border-radius: 10px;
    padding: 5px;
    min-width: 80px;
}

    )");

}
void SettingsDialog::closeApplication()
{
    QApplication::quit(); // Завершаем приложение
}
void SettingsDialog::onColorSelected(int index)
{
    emit colorChanged(colorCombo->itemData(index).toString());
}

void SettingsDialog::onTemperatureToggled(bool checked)
{
    emit temperatureToggle(checked);
}


