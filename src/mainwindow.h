#pragma once
#include <qmainwindow.h>
#include <qplaintextedit.h>
#include <qtabwidget.h>

class QTabWidget;
class QPlainTextEdit;

class MainWindow : public QMainWindow {
public:
  MainWindow();

private:
  void newTab();
  void closeTab(int index);

  // pointer to array tabs
  QTabWidget *m_tabs;
  int m_untitledCount = 0;

  void setupMenus();
  QPlainTextEdit *currentEditor() const;
};
