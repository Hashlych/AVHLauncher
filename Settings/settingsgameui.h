#ifndef SETTINGSGAMEUI_H
#define SETTINGSGAMEUI_H

#include <QWidget>
#include <QGridLayout>
#include <QLineEdit>
#include <QHash>

#include "settings_utils.h"

class SettingsGameUI : public QWidget
{
  Q_OBJECT

public:
  explicit SettingsGameUI(QWidget *parent = nullptr);

  void BuildUI();
  void AddFieldsToUI(const SETTINGS::CHB_Hash &fields);

  void SetFields(const QList<QPair<SETTINGS::REFS,QVariant>> &fields);

  QList<QPair<SETTINGS::REFS,QVariant>> GetFields() const;

private:
  void BuildFields_Checkbox();

  QGridLayout *_lay = nullptr;
  QPair<quint16,quint16> _current_grid_coord = {0,0};

  struct {
    QLabel    *lb = nullptr;
    QLineEdit *fd = nullptr;
  } _player_name;

  SETTINGS::CHB_Hash _chb_fields;
};

#endif // SETTINGSGAMEUI_H
