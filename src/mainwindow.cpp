#include "mainwindow.h"
#include <QPlainTextEdit>
#include <QToolButton>
#include <qobject.h>
#include <qtabwidget.h>
#include <qtoolbutton.h>
#include <qwidget.h>

MainWindow::MainWindow() {
  setWindowTitle("Eton");
  resize(800, 600);

  m_tabs = new QTabWidget(this);
  m_tabs->setTabsClosable(true);
  m_tabs->setMovable(true);
  setCentralWidget(m_tabs);

  auto *addButton = new QToolButton(this);
  addButton->setText("+");
  m_tabs->setCornerWidget(addButton);

  connect(addButton, &QToolButton::clicked, this, &MainWindow::newTab);
  connect(m_tabs, &QTabWidget::tabCloseRequested, this, &MainWindow::closeTab);

  newTab();
}

void MainWindow::newTab() {
  auto *editor = new QPlainTextEdit;
  ++m_untitledCount;
  int index =
      m_tabs->addTab(editor, QString("Untitled %1").arg(m_untitledCount));
  m_tabs->setCurrentIndex(index);
  editor->setFocus();
}

void MainWindow::closeTab(int index) {
  QWidget *editor = m_tabs->widget(index);
  m_tabs->removeTab(index);
  delete editor;

  if (m_tabs->count() == 0) {
    newTab();
  }
}
