#include "settingsgraphicsui.h"

using namespace SETTINGS;

SettingsGraphicsUI::SettingsGraphicsUI(QWidget *parent)
    : QWidget{parent}
{
}

void SettingsGraphicsUI::BuildUI()
{
  this->setLayout((_lay = new QGridLayout()));

  // build fields:
  this->BuildFields_Slider();
  this->BuildFields_CheckBox();
  this->BuildFields_ComboBox();

  // add fields to UI:
  this->AddFieldsToUI({REFS::RESOLUTION,REFS::SHADER_LVL,REFS::FOG_INTENSITY,REFS::FOG_QUALITY,REFS::PARTICULES_QUALITY,
                       REFS::SHUTTLE_AMOUNT,REFS::REFLECTIONS,REFS::BG_RESOLUTION_FACTOR,REFS::PLANET_RESOLUTION_FACTOR,
                       REFS::PLAYER_SHADOWS,REFS::LARGE_OBJ_SHADOWS,REFS::INSTANCED_SHADOWS,REFS::OWN_SHADOW_MAPSIZE,
                       REFS::GLOBAL_SHADOW_MAPSIZE,REFS::SUPER_SAMPLING,REFS::FPS_LIMIT,REFS::GAMMA,REFS::VSYNC,REFS::BLOOM,
                       REFS::AMBIANT_OCCLUSION,REFS::SLOW_RIFT_LIGHTNING,REFS::SHOW_FPS,REFS::SHOW_FPS_GRAPH});
}

void SettingsGraphicsUI::AddFieldsToUI(const QList<REFS> &fields)
{
  quint16 r = _current_grid_coord.first, c = _current_grid_coord.second, tmp = 0;
  REFS ref;

  for (qint32 n = 0; n < fields.size(); n++) {
    ref = fields.at(n);

    if (_cbb_fields.contains(ref)) {
      _lay->addWidget(_cbb_fields.value(ref).lb, r, c, 1, 1);
      _lay->addWidget(_cbb_fields.value(ref).fd, r, c + 1, 1, 1);
    } else if (_sld_fields.contains(ref)) {
      _sld_fields.value(ref).lay->addWidget(_sld_fields.value(ref).fd);
      _sld_fields.value(ref).lay->addWidget(_sld_fields.value(ref).lb_val);

      _lay->addWidget(_sld_fields.value(ref).lb, r, c, 1, 1);
      _lay->addLayout(_sld_fields.value(ref).lay, r, c + 1, 1, 1);
    } else if (_chb_fields.contains(ref)) {
      _lay->addWidget(_chb_fields.value(ref).lb, r, c, 1, 1);
      _lay->addWidget(_chb_fields.value(ref).fd, r, c + 1, 1, 1);
    } else
      continue;

    if (c < 5)
      c += 2;
    else
      c = 0;

    if (tmp < 3)
      tmp++;
    else {
      r++;
      tmp = 0;
    }
  }

  _current_grid_coord = {r,c};
}

void SettingsGraphicsUI::BuildFields_Slider()
{
  _sld_fields.insert(REFS::FPS_LIMIT, {new QHBoxLayout(), new QLabel("FPS limit"), new QLabel("0"), new QSlider()});
  _sld_fields.insert(REFS::GAMMA, {new QHBoxLayout(), new QLabel("Gamma"), new QLabel("1"), new QSlider()});

  _sld_fields.value(REFS::FPS_LIMIT).fd->setRange(0, 512);
  _sld_fields.value(REFS::FPS_LIMIT).fd->setOrientation(Qt::Orientation::Horizontal);
  _sld_fields.value(REFS::GAMMA).fd->setRange(0, 100);
  _sld_fields.value(REFS::GAMMA).fd->setOrientation(Qt::Orientation::Horizontal);
  _sld_fields.value(REFS::GAMMA).fd->setSingleStep(1);

  connect(_sld_fields.value(REFS::FPS_LIMIT).fd, &QSlider::valueChanged, this, &SettingsGraphicsUI::SL_OnSliderChanged);
  connect(_sld_fields.value(REFS::GAMMA).fd, &QSlider::valueChanged, this, &SettingsGraphicsUI::SL_OnSliderChanged);
}

void SettingsGraphicsUI::BuildFields_CheckBox()
{
  _chb_fields.insert(REFS::VSYNC, {new QLabel("V-Sync"), new QCheckBox()});
  _chb_fields.insert(REFS::BLOOM, {new QLabel("Bloom"), new QCheckBox()});
  _chb_fields.insert(REFS::AMBIANT_OCCLUSION, {new QLabel("Ambiant occlusion"), new QCheckBox()});
  _chb_fields.insert(REFS::SLOW_RIFT_LIGHTNING, {new QLabel("Slow rift lightning"), new QCheckBox()});
  _chb_fields.insert(REFS::SHOW_FPS, {new QLabel("Show FPS"), new QCheckBox()});
  _chb_fields.insert(REFS::SHOW_FPS_GRAPH, {new QLabel("Show FPS graph"), new QCheckBox()});
}

void SettingsGraphicsUI::BuildFields_ComboBox()
{
  _cbb_fields.insert(REFS::RESOLUTION, {new QLabel("Resolution"), new QComboBox()});
  _cbb_fields.insert(REFS::SHADER_LVL, {new QLabel("Shaders"), new QComboBox()});
  _cbb_fields.insert(REFS::FOG_INTENSITY, {new QLabel("Fog intensity"), new QComboBox()});
  _cbb_fields.insert(REFS::FOG_QUALITY, {new QLabel("Fog quality"), new QComboBox()});
  _cbb_fields.insert(REFS::PARTICULES_QUALITY, {new QLabel("Particles quality"), new QComboBox()});
  _cbb_fields.insert(REFS::SHUTTLE_AMOUNT, {new QLabel("Shuttle amout"), new QComboBox()});
  _cbb_fields.insert(REFS::REFLECTIONS, {new QLabel("Reflections"), new QComboBox()});
  _cbb_fields.insert(REFS::VSYNC, {new QLabel("V-Sync"), new QComboBox()});
  _cbb_fields.insert(REFS::BG_RESOLUTION_FACTOR, {new QLabel("Background resolution factor"), new QComboBox()});
  _cbb_fields.insert(REFS::PLANET_RESOLUTION_FACTOR, {new QLabel("Planet resolution factor"), new QComboBox()});
  _cbb_fields.insert(REFS::PLAYER_SHADOWS, {new QLabel("Player shadows"), new QComboBox()});
  _cbb_fields.insert(REFS::LARGE_OBJ_SHADOWS, {new QLabel("Large object shadows"), new QComboBox()});
  _cbb_fields.insert(REFS::INSTANCED_SHADOWS, {new QLabel("Instanced shadows"), new QComboBox()});
  _cbb_fields.insert(REFS::OWN_SHADOW_MAPSIZE, {new QLabel("Own shadow mapsize"), new QComboBox()});
  _cbb_fields.insert(REFS::GLOBAL_SHADOW_MAPSIZE, {new QLabel("Global shadow mapsize"), new QComboBox()});
  _cbb_fields.insert(REFS::SUPER_SAMPLING, {new QLabel("Super sampling"), new QComboBox()});

  _cbb_fields.value(REFS::SHADER_LVL).fd->addItem("Normal", QVariant(1));
  _cbb_fields.value(REFS::SHADER_LVL).fd->addItem("Compatibility", QVariant(2));

  _cbb_fields.value(REFS::FOG_INTENSITY).fd->addItem("Off", QVariant(0));
  _cbb_fields.value(REFS::FOG_INTENSITY).fd->addItem("Few", QVariant(0.5));
  _cbb_fields.value(REFS::FOG_INTENSITY).fd->addItem("Normal", QVariant(1));
  _cbb_fields.value(REFS::FOG_INTENSITY).fd->addItem("Lots", QVariant(1.5));
  _cbb_fields.value(REFS::FOG_INTENSITY).fd->addItem("Intense", QVariant(2));

  _cbb_fields.value(REFS::FOG_QUALITY).fd->addItem("Low", QVariant(0));
  _cbb_fields.value(REFS::FOG_QUALITY).fd->addItem("Medium", QVariant(0.5));
  _cbb_fields.value(REFS::FOG_QUALITY).fd->addItem("High", QVariant(1));
  _cbb_fields.value(REFS::FOG_QUALITY).fd->addItem("Very High", QVariant(1.5));

  _cbb_fields.value(REFS::PARTICULES_QUALITY).fd->addItem("Low", QVariant(0));
  _cbb_fields.value(REFS::PARTICULES_QUALITY).fd->addItem("Medium", QVariant(0));
  _cbb_fields.value(REFS::PARTICULES_QUALITY).fd->addItem("High", QVariant(0));

  _cbb_fields.value(REFS::SHUTTLE_AMOUNT).fd->addItem("Off", QVariant(0));
  _cbb_fields.value(REFS::SHUTTLE_AMOUNT).fd->addItem("Few", QVariant(0.5));
  _cbb_fields.value(REFS::SHUTTLE_AMOUNT).fd->addItem("Medium", QVariant(1));
  _cbb_fields.value(REFS::SHUTTLE_AMOUNT).fd->addItem("Many", QVariant(1.5));
  _cbb_fields.value(REFS::SHUTTLE_AMOUNT).fd->addItem("Obnoxious", QVariant(2));

  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("Subsampling x0.25", QVariant(0));
  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("Subsampling x0.5", QVariant(0.5));
  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("None", QVariant(1));
  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("SS x1.5", QVariant(1.5));
  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("SS x2", QVariant(2));
  _cbb_fields.value(REFS::SUPER_SAMPLING).fd->addItem("SS x4", QVariant(2.5));

  _cbb_fields.value(REFS::REFLECTIONS).fd->addItem("None", QVariant(0));
  _cbb_fields.value(REFS::REFLECTIONS).fd->addItem("Background", QVariant(0.5));
  _cbb_fields.value(REFS::REFLECTIONS).fd->addItem("Everything", QVariant(1));

  _cbb_fields.value(REFS::BG_RESOLUTION_FACTOR).fd->addItem("Low", QVariant(0));
  _cbb_fields.value(REFS::BG_RESOLUTION_FACTOR).fd->addItem("High", QVariant(0.5));
  _cbb_fields.value(REFS::BG_RESOLUTION_FACTOR).fd->addItem("Very High", QVariant(1));
  _cbb_fields.value(REFS::BG_RESOLUTION_FACTOR).fd->addItem("Ultra", QVariant(1.5));

  _cbb_fields.value(REFS::PLANET_RESOLUTION_FACTOR).fd->addItem("Very Low", QVariant(0));
  _cbb_fields.value(REFS::PLANET_RESOLUTION_FACTOR).fd->addItem("Low", QVariant(0.5));
  _cbb_fields.value(REFS::PLANET_RESOLUTION_FACTOR).fd->addItem("High", QVariant(1));
  _cbb_fields.value(REFS::PLANET_RESOLUTION_FACTOR).fd->addItem("Very High", QVariant(1.5));
  _cbb_fields.value(REFS::PLANET_RESOLUTION_FACTOR).fd->addItem("Ultra", QVariant(2));
}

void SettingsGraphicsUI::SL_OnSliderChanged(int value)
{
  QSlider *sld = qobject_cast<QSlider*>(sender());

  if (sld) {
    SLD_FieldsIterator it = _sld_fields.begin(), ite = _sld_fields.end();
    for (; it != ite; it++) {
      if ((*it).fd == sld) {
        (*it).lb_val->setText(QString::number(value));
        break;
      }
    }
  }
}

QList<QPair<SETTINGS::REFS,QVariant>> SettingsGraphicsUI::GetFields(const QList<REFS> &refs) const
{
  QList<QPair<REFS,QVariant>> ret;

  for (int n = 0; n < refs.size(); n++) {
    if (_cbb_fields.contains(refs.at(n))) {
      ret.append({refs.at(n), QVariant(_cbb_fields.value(refs.at(n)).fd->currentData(Qt::UserRole))});
    } else if (_chb_fields.contains(refs.at(n))) {
      ret.append({refs.at(n), QVariant(_chb_fields.value(refs.at(n)).fd->isChecked())});
    } else if (_sld_fields.contains(refs.at(n))) {
      ret.append({refs.at(n), QVariant(_sld_fields.value(refs.at(n)).fd->value())});
    }
  }

  return ret;
}

QDataStream & operator << (QDataStream &stream, const SettingsGraphicsUI &obj)
{
  QList<QPair<REFS,QVariant>> fields = obj.GetFields({REFS::RESOLUTION,REFS::SHADER_LVL,REFS::FOG_INTENSITY,REFS::FOG_QUALITY,REFS::PARTICULES_QUALITY,
                                                       REFS::SHUTTLE_AMOUNT,REFS::REFLECTIONS,REFS::BG_RESOLUTION_FACTOR,REFS::PLANET_RESOLUTION_FACTOR,
                                                       REFS::PLAYER_SHADOWS,REFS::LARGE_OBJ_SHADOWS,REFS::INSTANCED_SHADOWS,REFS::OWN_SHADOW_MAPSIZE,
                                                       REFS::GLOBAL_SHADOW_MAPSIZE,REFS::SUPER_SAMPLING,REFS::FPS_LIMIT,REFS::GAMMA,REFS::VSYNC,REFS::BLOOM,
                                                       REFS::AMBIANT_OCCLUSION,REFS::SLOW_RIFT_LIGHTNING,REFS::SHOW_FPS,REFS::SHOW_FPS_GRAPH});

  QList<QPair<REFS,QVariant>>::const_iterator it = fields.constBegin(), ite = fields.constEnd();

  for (; it != ite; it++) {

  }

  return stream;
}

QDataStream & operator >> (QDataStream &stream, SettingsGraphicsUI &obj)
{
  return stream;
}
