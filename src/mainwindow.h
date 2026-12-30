#pragma once
#include <qmainwindow.h>
#include <qtabwidget.h>

class QTabWidget;

class MainWindow : public QMainWindow {
public:
  MainWindow();

private:
  void newTab();
  void closeTab(int index);

  // pointer to array tabs
  QTabWidget *m_tabs;
  int m_untitledCount = 0;
};
