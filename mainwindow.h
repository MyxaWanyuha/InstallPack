#pragma once
#include <QMainWindow>
#include <QMap>

class QLabel;
class QComboBox;
class QPushButton;

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget* parent = nullptr);
  ~MainWindow() = default;

 private slots:
  void onNextClicked();
  void onBackClicked();
  void onInstallClicked();

 private:
  /**
   * Извлечение ресурса во временный файл и установка
   */
  void extractAndInstallPackage(const QString& resourcePath);

 private:
  QMap<QString, QString>
      m_packageToResource{};            //!< Отображаемое имя - название пакета
  QLabel* m_infoLabel = nullptr;        //!< Надпись с именем
  QLabel* m_installLabel = nullptr;     //!< Надпись с уведомление об установке
  QComboBox* m_comboBox = nullptr;      //!< Список пакетов для установки
  QPushButton* m_nextButton = nullptr;  //!< Кнопка "Далее"
  QPushButton* m_backButton = nullptr;  //!< Кнопка "Назад"
  QPushButton* m_installButton = nullptr;  //!< Кнопка "Установить"
};
