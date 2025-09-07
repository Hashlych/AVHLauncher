#ifndef MWIN_H
#define MWIN_H

#include <QMainWindow>
#include "Settings/settingsui.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MWin; }
QT_END_NAMESPACE

class MWin : public QMainWindow
{
  Q_OBJECT

public:
  MWin(QWidget *parent = nullptr);
  ~MWin();

private:
  Ui::MWin *ui;
  QGridLayout *_lay = nullptr;
  SettingsUI *_stg_ui = nullptr;
};
#endif // MWIN_H
