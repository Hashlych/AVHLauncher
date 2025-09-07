#ifndef SETTINGSSOUNDUI_H
#define SETTINGSSOUNDUI_H

#include <QWidget>
#include <QGridLayout>
#include <QHash>
#include <QDataStream>

#include "settings_utils.h"

class SettingsSoundUI : public QWidget
{
  Q_OBJECT

public:
  explicit SettingsSoundUI(QWidget *parent = nullptr);

  void BuildUI();
  void AddFieldsToUI(const SETTINGS::SLD_Hash &fields);
  void AddFieldsToUI(const SETTINGS::CHB_Hash &fields);

  void SetFields(const QList<QPair<SETTINGS::REFS,QVariant>> &fields);

  QList<QPair<SETTINGS::REFS,QVariant>> GetFields(const QList<SETTINGS::REFS> &refs) const;

private slots:
  void SL_OnSliderChanged(const int &value);

private:
  void BuildFields_Slider();
  void BuildFields_Checkbox();

  QGridLayout *_lay = nullptr;
  QPair<quint16,quint16> _current_grid_coord = {0,0};
  SETTINGS::SLD_Hash _sld_fields;
  SETTINGS::CHB_Hash _chb_fields;
};

QDataStream & operator << (QDataStream &stream, const SettingsSoundUI &obj);
QDataStream & operator >> (QDataStream &stream, SettingsSoundUI &obj);

#endif // SETTINGSSOUNDUI_H
