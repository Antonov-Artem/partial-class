#ifndef EDITGENERATEDCLASSWINDOW_H
#define EDITGENERATEDCLASSWINDOW_H

#include <QCheckBox>
#include <QGroupBox>
#include <QMap>
#include <QVBoxLayout>
#include <QWidget>
#include "ClassParser.h"

class EditGeneratedClassWindow final : public QWidget {
    Q_OBJECT

    ClassParser parser;
    QVBoxLayout *layout;
    QMap<std::string, QCheckBox *> checkboxes;

public:
    explicit EditGeneratedClassWindow(ClassParser parser, QWidget *parent = nullptr);
    ~EditGeneratedClassWindow() override;

private slots:
    void onGenerateButtonClicked();
};

#endif // EDITGENERATEDCLASSWINDOW_H
