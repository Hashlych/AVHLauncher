#include "mwin.h"
#include "ui_mwin.h"

MWin::MWin(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MWin)
{
  ui->setupUi(this);

  this->centralWidget()->setLayout((_lay = new QGridLayout()));
  _stg_ui = new SettingsUI();
  _stg_ui->BuildUI();

  _lay->addWidget(_stg_ui, 0, 0, 1, 1);
}

MWin::~MWin()
{
  delete ui;
}

