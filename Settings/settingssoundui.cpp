#include "settingssoundui.h"

using namespace SETTINGS;

SettingsSoundUI::SettingsSoundUI(QWidget *parent)
    : QWidget{parent}
{
}

void SettingsSoundUI::BuildUI()
{
  this->setLayout((_lay = new QGridLayout()));

  // build objects:
  this->BuildFields_Slider();
  this->BuildFields_Checkbox();

  // add objects to UI:
  this->AddFieldsToUI(_sld_fields);
  this->AddFieldsToUI(_chb_fields);
}

void SettingsSoundUI::BuildFields_Slider()
{
  _sld_fields.insert(REFS::MASTER_VOL, {new QHBoxLayout(), new QLabel("Master volume"), new QLabel("1"), new QSlider()});
  _sld_fields.insert(REFS::MUSIC_VOL, {new QHBoxLayout(), new QLabel("Music volume"), new QLabel("1"), new QSlider()});
  _sld_fields.insert(REFS::EFFECT_VOL, {new QHBoxLayout(), new QLabel("Effect volume"), new QLabel("1"), new QSlider()});
  _sld_fields.insert(REFS::UI_VOL, {new QHBoxLayout(), new QLabel("UI volume"), new QLabel("1"), new QSlider()});
  _sld_fields.insert(REFS::WEAPON_VOL, {new QHBoxLayout(), new QLabel("Weapon volume"), new QLabel("1"), new QSlider()});
  _sld_fields.insert(REFS::SILENCE_DURATION, {new QHBoxLayout(), new QLabel("Silence duration"), new QLabel("1"), new QSlider()});

  QHash<REFS,SETTINGS::S_SLIDER>::iterator it = _sld_fields.begin(), ite = _sld_fields.end();

  for (; it != ite; it++) {
    (*it).fd->setOrientation(Qt::Horizontal);
    (*it).fd->setRange(1, 100);
    (*it).fd->setValue(1);

    connect((*it).fd, &QSlider::valueChanged, this, &SettingsSoundUI::SL_OnSliderChanged);
  }
}

void SettingsSoundUI::BuildFields_Checkbox()
{
  _chb_fields.insert(REFS::MUTE_FOCUS_LOST, {new QLabel("Mute when focus lost"), new QCheckBox()});
  _chb_fields.insert(REFS::REVERB, {new QLabel("Reverb"), new QCheckBox()});
}

void SettingsSoundUI::AddFieldsToUI(const SETTINGS::SLD_Hash &fields)
{
  int r = _current_grid_coord.first, c = _current_grid_coord.second, tmp = 0;
  SLD_FieldsConstIterator it = fields.constBegin(), ite = fields.constEnd();

  for (; it != ite; it++) {
    (*it).lay->addWidget((*it).fd);
    (*it).lay->addWidget((*it).lb_val);
    _lay->addWidget((*it).lb, r, c, 1, 1);
    _lay->addLayout((*it).lay, r, c + 1, 1, 1);

    if (c < (_current_grid_coord.second + 5))
      c+=2;
    else
      c = 0;

    if (tmp < 3)
      tmp++;
    else {
      r++;
      tmp = 0;
    }
  } // end for each field

  _current_grid_coord = {r,c};
}

void SettingsSoundUI::AddFieldsToUI(const SETTINGS::CHB_Hash &fields)
{
  quint16 r = _current_grid_coord.first, c = _current_grid_coord.second, tmp = 0;
  CHB_FieldsConstIterator it = fields.constBegin(), ite = fields.constEnd();

  for (; it != ite; it++) {
    _lay->addWidget((*it).lb, r, c, 1, 1);
    _lay->addWidget((*it).fd, r, c + 1, 1, 1);

    if (c < (_current_grid_coord.second + 5))
      c += 2;
    else
      c = 0;

    if (tmp < 3)
      tmp++;
    else {
      r++;
      tmp = 0;
    }
  } // end for each fields

  _current_grid_coord = {r,c};
}


void SettingsSoundUI::SL_OnSliderChanged(const int &value)
{
  QSlider *sld = qobject_cast<QSlider*>(sender());

  if (sld) {
    SLD_FieldsConstIterator it = _sld_fields.begin(), ite = _sld_fields.end();
    for (; it != ite; it++) {
      if ((*it).fd == sld) {
        (*it).lb_val->setText(QString::number(value));
        break;
      }
    }
  }
}


void SettingsSoundUI::SetFields(const QList<QPair<REFS,QVariant>> &fields)
{
  for (int n = 0; n < fields.size(); n++) {
    if (_sld_fields.contains(fields.at(n).first)) {
      _sld_fields.value(fields.at(n).first).fd->setValue(fields.at(n).second.toInt());
    }
  }
}

QList<QPair<SETTINGS::REFS,QVariant>> SettingsSoundUI::GetFields(const QList<REFS> &refs) const
{
  QList<QPair<REFS,QVariant>> ret;

  for (int n = 0; n < refs.size(); n++) {
    if (_sld_fields.contains(refs.at(n))) {
      ret.append({refs.at(n), QVariant(_sld_fields.value(refs.at(n)).fd->value())});
    }
  }

  return ret;
}


QDataStream & operator << (QDataStream &stream, const SettingsSoundUI &obj)
{
  QList<QPair<SETTINGS::REFS,QVariant>> fields = obj.GetFields({MASTER_VOL,MUSIC_VOL,EFFECT_VOL,UI_VOL,WEAPON_VOL,
                                                                 SILENCE_DURATION,MUTE_FOCUS_LOST,REVERB});

  stream << obj.size();

  for (qint32 n = 0; n < fields.size(); n++) {
    switch (fields.at(n).first) {
    case SETTINGS::MUTE_FOCUS_LOST:
    case SETTINGS::REVERB:
      stream << fields.at(n).second.toBool();
      break;

    case SETTINGS::MASTER_VOL:
    case SETTINGS::MUSIC_VOL:
    case SETTINGS::EFFECT_VOL:
    case SETTINGS::WEAPON_VOL:
    case SETTINGS::SILENCE_DURATION:
      stream << fields.at(n).second.toReal();
      break;

    default:
      break;
    }
  }

  return stream;
}

QDataStream & operator >> (QDataStream &stream, SettingsSoundUI &obj)
{
  QList<QPair<SETTINGS::REFS,QVariant>> fields;
  qint32 size = 0;
  bool chb;
  qreal rval = 0.0;

  stream >> size;

  for (qint32 n = 0; n < size; n++) {
    if (n == (size - 2)) {
      stream >> chb;
      fields.append({SETTINGS::REFS::MUTE_FOCUS_LOST, chb});
    } else if (n == (size - 1)) {
      stream >> chb;
      fields.append({SETTINGS::REFS::REVERB, chb});
    } else {
      stream >> rval;
      fields.append({(SETTINGS::REFS)n, rval});
      rval = 0.0;
    }
  }

  obj.SetFields(fields);

  return stream;
}
