#include "settingsgameui.h"

using namespace SETTINGS;

SettingsGameUI::SettingsGameUI(QWidget *parent)
    : QWidget{parent}
{
}

void SettingsGameUI::BuildUI()
{
  this->setLayout((_lay = new QGridLayout()));

  _player_name = {new QLabel("Player name"), new QLineEdit()};

  _lay->addWidget(_player_name.lb, _current_grid_coord.first, _current_grid_coord.second, 1, 1);
  _lay->addWidget(_player_name.fd, _current_grid_coord.first, _current_grid_coord.second + 1, 1, 1);

  _current_grid_coord.first++;
  _current_grid_coord.second = 0;

  this->BuildFields_Checkbox();
  this->AddFieldsToUI(_chb_fields);
}

void SettingsGameUI::BuildFields_Checkbox()
{
  _chb_fields.insert(REFS::PRESS_SPACE, {new QLabel("Press Space in loading screen"), new QCheckBox()});
  _chb_fields.insert(REFS::AUTOPAY_CREW, {new QLabel("Autopay crew"), new QCheckBox()});
  _chb_fields.insert(REFS::DRIVER_WARNINGS, {new QLabel("Show driver warnings"), new QCheckBox()});
  _chb_fields.insert(REFS::RETROGRADE, {new QLabel("Show retrograde marker"), new QCheckBox()});
  _chb_fields.insert(REFS::PROGRADE, {new QLabel("Show prograde marker"), new QCheckBox()});
  _chb_fields.insert(REFS::AUTOSAVE_BUILD, {new QLabel("Autosave in build mode"), new QCheckBox()});
  _chb_fields.insert(REFS::PAUSE_BUILD, {new QLabel("Pause in build mode"), new QCheckBox()});
  _chb_fields.insert(REFS::SEND_CRASH, {new QLabel("Send crash reports"), new QCheckBox()});
  _chb_fields.insert(REFS::SEND_STATS, {new QLabel("Send statistics"), new QCheckBox()});
  _chb_fields.insert(REFS::PAUSE_FOCUS, {new QLabel("Pause when focus lost"), new QCheckBox()});
  _chb_fields.insert(REFS::ENCY_POPUP, {new QLabel("Show encyclopedia popups"), new QCheckBox()});
  _chb_fields.insert(REFS::MISSION_ITEMS, {new QLabel("Mission items first"), new QCheckBox()});
}

void SettingsGameUI::AddFieldsToUI(const QHash<REFS,SETTINGS::S_CHECKBOX> &fields)
{
  QHash<REFS,SETTINGS::S_CHECKBOX>::const_iterator it = fields.begin(), ite = fields.end();
  int r = _current_grid_coord.first, c = _current_grid_coord.second, tmp = 0;

  for (; it != ite; it++) {
    if (_chb_fields.contains(it.key())) {
      _lay->addWidget((*it).lb, r, c, 1, 1);
      _lay->addWidget((*it).fd, r, c + 1, 1, 1);

      if (c < (_current_grid_coord.second + 4))
        c+=2;
      else
        c = 0;

      if (tmp < 2)
        tmp++;
      else {
        r++;
        tmp = 0;
      }
    }
  } // end for each fields

  _current_grid_coord = {r,c};
}


void SettingsGameUI::SetFields(const QList<QPair<REFS,QVariant>> &fields)
{
  for (int n = 0; n < fields.size(); n++) {
    QHash<REFS,SETTINGS::S_CHECKBOX>::iterator it = _chb_fields.find(fields.at(n).first);
    (*it).fd->setChecked(fields.at(n).second.toBool());
  }
}
