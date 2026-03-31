// settings_dialog.h

#ifndef SETTINGS_DIALOG_H
#define SETTINGS_DIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QComboBox>
#include <QCheckBox>

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);

signals:
    void colorChanged(QString color);
    void temperatureToggle(bool enabled);

private slots:
    void closeApplication();
    void onColorSelected(int index);
    void onTemperatureToggled(bool checked);

private:
    QPushButton *closeAppButton;
    QComboBox *colorCombo;
    QCheckBox *temperatureCheckbox;
};

#endif // SETTINGS_DIALOG_H
