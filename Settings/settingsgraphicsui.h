#ifndef SETTINGSGRAPHICSUI_H
#define SETTINGSGRAPHICSUI_H

#include <QWidget>
#include <QGridLayout>
#include <QHash>
#include <QDataStream>

#include "settings_utils.h"

class SettingsGraphicsUI : public QWidget
{
  Q_OBJECT

public:
  explicit SettingsGraphicsUI(QWidget *parent = nullptr);

  void BuildUI();
  void AddFieldsToUI(const QList<SETTINGS::REFS> &fields);

  void SetFields(const QList<QPair<SETTINGS::REFS,QVariant>> &fields);
  QList<QPair<SETTINGS::REFS,QVariant>> GetFields(const QList<SETTINGS::REFS> &refs) const;

private slots:
  void SL_OnSliderChanged(int value);

private:
  void BuildFields_Slider();
  void BuildFields_CheckBox();
  void BuildFields_ComboBox();

  QGridLayout *_lay = nullptr;
  QPair<quint16,quint16> _current_grid_coord = {0,0};

  SETTINGS::CBB_Hash  _cbb_fields;
  SETTINGS::SLD_Hash  _sld_fields;
  SETTINGS::CHB_Hash  _chb_fields;
};

QDataStream & operator << (QDataStream &stream, const SettingsGraphicsUI &obj);
QDataStream & operator >> (QDataStream &stream, SettingsGraphicsUI &obj);

#endif // SETTINGSGRAPHICSUI_H
