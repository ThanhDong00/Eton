#include "mainwindow.h"
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QToolButton>
#include <qaction.h>
#include <qkeysequence.h>
#include <qobject.h>
#include <qplaintextedit.h>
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

  setupMenus();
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

void MainWindow::setupMenus() {
  QMenu *fileMenu = menuBar()->addMenu("&File");

  QAction *newAction = fileMenu->addAction("New Tab");
  newAction->setShortcuts({QKeySequence("Ctrl+T"), QKeySequence("Ctrl+N")});
  connect(newAction, &QAction::triggered, this, &MainWindow::newTab);

  QAction *closeAction = fileMenu->addAction("Close Tab");
  closeAction->setShortcut(QKeySequence("Ctrl+W"));
  connect(closeAction, &QAction::triggered, this,
          [this] { closeTab(m_tabs->currentIndex()); });

  fileMenu->addSeparator();

  QAction *quitAction = fileMenu->addAction("Quit");
  quitAction->setShortcut(QKeySequence("Ctrl+Q"));
  connect(quitAction, &QAction::triggered, this, &QWidget::close);

  QMenu *editMenu = menuBar()->addMenu("&Edit");

  QAction *undoAction = editMenu->addAction("Undo");
  undoAction->setShortcut(QKeySequence::Undo);
  connect(undoAction, &QAction::triggered, this,
          [this] { currentEditor()->undo(); });

  QAction *redoAction = editMenu->addAction("Redo");
  redoAction->setShortcut(QKeySequence::Redo);
  connect(redoAction, &QAction::triggered, this,
          [this] { currentEditor()->redo(); });
}

QPlainTextEdit *MainWindow::currentEditor() const {
  return qobject_cast<QPlainTextEdit *>(m_tabs->currentWidget());
}
