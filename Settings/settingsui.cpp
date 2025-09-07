#include "settingsui.h"

SettingsUI::SettingsUI(QWidget *parent)
    : QWidget{parent}
{
}

void SettingsUI::BuildUI()
{
  this->setLayout((_lay = new QGridLayout()));

  _game = {new QGroupBox("Game"), new QHBoxLayout(), new SettingsGameUI()};
  _graphics = {new QGroupBox("Graphics"), new QHBoxLayout(), new SettingsGraphicsUI()};
  _sound = {new QGroupBox("Sound"), new QHBoxLayout(), new SettingsSoundUI()};

  _game.ui->BuildUI();
  _graphics.ui->BuildUI();
  _sound.ui->BuildUI();

  _game.lay->addWidget(_game.ui);
  _graphics.lay->addWidget(_graphics.ui);
  _sound.lay->addWidget(_sound.ui);

  _game.box->setLayout(_game.lay);
  _graphics.box->setLayout(_graphics.lay);
  _sound.box->setLayout(_sound.lay);

  _lay->addWidget(_game.box, 0, 0, 1, 1);
  _lay->addWidget(_graphics.box, 0, 1, 1, 1);
  _lay->addWidget(_sound.box, 1, 0, 1, 1);
}
