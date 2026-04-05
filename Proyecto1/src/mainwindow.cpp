#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "lexer/LexicalAnalyzer.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include "reports/ReportGenerator.h"
#include <QDesktopServices>
#include <QUrl>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QString texto = ui->textEdit->toPlainText();
    if(texto.isEmpty()) return;

    LexicalAnalyzer lexer(texto.toStdString());
    lexer.analyze();

    // Preparamos la tabla (4 columnas)
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels({"Token", "Lexema", "Línea", "Columna"});
    ui->tableWidget->setRowCount(lexer.tokens.size()); // Tantas filas como tokens

    // Llenamos la tabla usando un ciclo
    for (size_t i = 0; i < lexer.tokens.size(); ++i) {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(lexer.tokens[i].getTypeString())));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(lexer.tokens[i].lexeme)));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(lexer.tokens[i].line)));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(lexer.tokens[i].column)));
    }

    // Preparamos la tabla de errores (5 columnas)
    ui->tableWidgetErrores->setColumnCount(5);
    ui->tableWidgetErrores->setHorizontalHeaderLabels({"Lexema", "Tipo", "Descripción", "Línea", "Columna"});
    ui->tableWidgetErrores->setRowCount(lexer.errors.size());

    // Llenamos la tabla de errores
    for (size_t i = 0; i < lexer.errors.size(); ++i) {
        ui->tableWidgetErrores->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(lexer.errors[i].lexeme)));
        ui->tableWidgetErrores->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(lexer.errors[i].type)));
        ui->tableWidgetErrores->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(lexer.errors[i].description)));
        ui->tableWidgetErrores->setItem(i, 3, new QTableWidgetItem(QString::number(lexer.errors[i].line)));
        ui->tableWidgetErrores->setItem(i, 4, new QTableWidgetItem(QString::number(lexer.errors[i].column)));
    }
    qDebug() << "Analisis finalizado. Tokens encontrados:" << lexer.tokens.size();

    // Solo generamos reporte si el análisis fue exitoso (sin errores críticos)
    if (!lexer.tokens.empty()) {
        qDebug() << "Llamando al generador de reportes...";
        ReportGenerator::generatePatientReport(lexer.tokens);
        ReportGenerator::generateMedicoReport(lexer.tokens);
        ReportGenerator::generateCitaReport(lexer.tokens);
        ReportGenerator::generateStatsReport(lexer.tokens);
        ReportGenerator::generateGraphviz(lexer.tokens);
    } else {
        qDebug() << "No se llamo al reporte porque la lista de tokens esta vacia.";
    }
    ReportGenerator::generateErrorReport(lexer);

}

void MainWindow::on_pushButton_2_clicked()
{    // Abre la ventana para seleccionar solo archivos .med o .txt [cite: 212, 268]
    QString fileName = QFileDialog::getOpenFileName(this, "Abrir Archivo Médico", "", "Archivos Med (*.med);;Texto (*.txt)");

    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            // Pone todo el contenido del archivo en tu cuadro de texto [cite: 212]
            ui->textEdit->setPlainText(in.readAll());
            file.close();
        }
    }

}


void MainWindow::on_pushButton_3_clicked()
{
    QString ruta = QDir::currentPath() + "/Reporte_Pacientes.html";


    QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}


void MainWindow::on_pushButton_4_clicked()
{
    QString ruta = QDir::currentPath() + "/Reporte_Medicos.html";

    QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}


void MainWindow::on_pushButton_5_clicked()
{
    QString ruta = QDir::currentPath() + "/Reporte_Citas.html";

    QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}


void MainWindow::on_pushButton_6_clicked()
{
    QString ruta = QDir::currentPath() + "/Reporte_Estadistico.html";

    QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}


void MainWindow::on_pushButton_7_clicked()
{
    QString ruta = QDir::currentPath() + "/Reporte_Errores.html";

    QDesktopServices::openUrl(QUrl::fromLocalFile(ruta));
}


