#include "mainwindow.h"
#include <QComboBox>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QResource>
#include <QTemporaryDir>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  QString packageDir = ":/packages/";
  m_packageToResource["postgresql"] =
      packageDir + "postgresql_17+282ubuntu1_all.deb";
  m_packageToResource["slapd"] =
      packageDir + "slapd_2.6.10+dfsg-1ubuntu2.1_amd64.deb";
  m_packageToResource["wine"] =
      packageDir + "wine_10.0~repack-6ubuntu1_all.deb";

  auto centralWidget = new QWidget(this);
  setCentralWidget(centralWidget);

  auto mainLayout = new QVBoxLayout(centralWidget);
  mainLayout->addStretch();

  auto centerLayout = new QHBoxLayout();
  centerLayout->addStretch();

  m_infoLabel = new QLabel("Саблин");
  m_infoLabel->setAlignment(Qt::AlignCenter);
  centerLayout->addWidget(m_infoLabel);

  m_installLabel = new QLabel("Установка...");
  m_installLabel->setAlignment(Qt::AlignCenter);
  m_installLabel->setVisible(false);
  centerLayout->addWidget(m_installLabel);

  m_comboBox = new QComboBox();
  for (const auto& packetName : m_packageToResource.keys()) {
    m_comboBox->addItem(packetName);
  }

  m_comboBox->setVisible(false);
  centerLayout->addWidget(m_comboBox);
  centerLayout->addStretch();
  mainLayout->addLayout(centerLayout);
  mainLayout->addStretch();

  m_backButton = new QPushButton("Назад");
  m_backButton->setVisible(false);

  auto bottomLayout = new QHBoxLayout();
  bottomLayout->addWidget(m_backButton);
  bottomLayout->addStretch();

  m_nextButton = new QPushButton("Далее");
  bottomLayout->addWidget(m_nextButton);

  m_installButton = new QPushButton("Установить");
  m_installButton->setVisible(false);
  bottomLayout->addWidget(m_installButton);

  mainLayout->addLayout(bottomLayout);

  connect(m_nextButton, &QPushButton::clicked, this,
          &MainWindow::onNextClicked);
  connect(m_backButton, &QPushButton::clicked, this,
          &MainWindow::onBackClicked);
  connect(m_installButton, &QPushButton::clicked, this,
          &MainWindow::onInstallClicked);

  setMinimumSize(800, 600);
}

void MainWindow::onNextClicked() {
  m_infoLabel->setVisible(!m_infoLabel->isVisible());
  m_comboBox->setVisible(!m_comboBox->isVisible());
  m_nextButton->setVisible(!m_nextButton->isVisible());
  m_backButton->setVisible(!m_backButton->isVisible());
  m_installButton->setVisible(!m_installButton->isVisible());
}

void MainWindow::onBackClicked() {
  m_infoLabel->setVisible(!m_infoLabel->isVisible());
  m_comboBox->setVisible(!m_comboBox->isVisible());
  m_nextButton->setVisible(!m_nextButton->isVisible());
  m_backButton->setVisible(!m_backButton->isVisible());
  m_installButton->setVisible(!m_installButton->isVisible());
}

void MainWindow::onInstallClicked() {
  m_installLabel->setVisible(true);
  m_comboBox->setVisible(false);
  extractAndInstallPackage(
      m_packageToResource.value(m_comboBox->currentText()));
  m_installLabel->setVisible(false);
  m_comboBox->setVisible(true);
}

void MainWindow::extractAndInstallPackage(const QString& resourcePath) {
  QResource packageResource(resourcePath);
  if (!packageResource.isValid()) {
    qDebug() << "Ресурс не найден:" << resourcePath;
    return;
  }

  QTemporaryDir tempDir;
  if (!tempDir.isValid()) {
    QMessageBox::critical(this, "Ошибка", "Не удалось создать временную папку");
    return;
  }

  QString tempFilePath = tempDir.path() + "/package.deb";
  QFile tempFile(tempFilePath);
  if (!tempFile.open(QIODevice::WriteOnly)) {
    QMessageBox::critical(this, "Ошибка", "Не удалось создать временный файл");
    return;
  }
  qint64 bytesWritten = tempFile.write((const char*)packageResource.data(),
                                       packageResource.size());
  tempFile.close();

  if (bytesWritten != packageResource.size()) {
    QMessageBox::critical(this, "Ошибка", "Ошибка записи во временный файл");
    return;
  }

  QString command = QString("sudo dpkg -i %1").arg(tempFilePath);
  int result = system(command.toUtf8().constData());

  if (result == 0) {
    QMessageBox::information(this, "Успешно", "Пакет установлен.");
  } else {
    QMessageBox::critical(this, "Ошибка", "Не удалось установить пакет");
  }
}
