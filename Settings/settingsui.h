#ifndef SETTINGSUI_H
#define SETTINGSUI_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>

#include "settingsgameui.h"
#include "settingsgraphicsui.h"
#include "settingssoundui.h"

class SettingsUI : public QWidget
{
  Q_OBJECT

public:
  explicit SettingsUI(QWidget *parent = nullptr);

  void BuildUI();

private:
  QGridLayout *_lay = nullptr;

  struct {
    QGroupBox *box = nullptr;
    QHBoxLayout *lay = nullptr;
    SettingsGameUI *ui = nullptr;
  } _game;

  struct {
    QGroupBox *box = nullptr;
    QHBoxLayout *lay = nullptr;
    SettingsGraphicsUI *ui = nullptr;
  } _graphics;

  struct {
    QGroupBox *box = nullptr;
    QHBoxLayout *lay = nullptr;
    SettingsSoundUI *ui = nullptr;
  } _sound;
};

#endif // SETTINGSUI_H
