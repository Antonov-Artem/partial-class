#include "EditGeneratedClassWindow.h"
#include <QCheckBox>
#include <QGroupBox> // ✅ Add this!
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "ClassGenerator.h"
#include "ClassParser.h"

EditGeneratedClassWindow::EditGeneratedClassWindow(ClassParser parser, QWidget *parent) :
    QWidget(parent), parser(parser) {
    setWindowTitle("Edit Generated Class");

    layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(16);

    parser.parse();
    const auto &attributesWithTypes = parser.getAttributesWithTypes();

    // ✅ Add an instruction label above the group
    auto *instructionLabel = new QLabel("Mark the attributes to be single-use:");
    layout->addWidget(instructionLabel);

    // ✅ Create a group box to hold the checkboxes
    auto *groupBox = new QGroupBox("Attributes");
    auto *groupLayout = new QVBoxLayout(groupBox);
    groupBox->setLayout(groupLayout);

    // ✅ Add checkboxes to the group’s layout instead of the main layout
    for (const auto &[attr, type]: attributesWithTypes) {
        QString checkboxText =
                QString("Attribute: %1 (Type: %2)").arg(QString::fromStdString(attr), QString::fromStdString(type));
        auto *checkbox = new QCheckBox(checkboxText, this);
        groupLayout->addWidget(checkbox);
        checkboxes[attr] = checkbox;
    }

    // ✅ Add the group box to the main layout
    layout->addWidget(groupBox);

    // ✅ Generate button stays the same
    auto *generateButton = new QPushButton("Generate Modified Class", this);
    layout->addWidget(generateButton);

    connect(generateButton, &QPushButton::clicked, this, &EditGeneratedClassWindow::onGenerateButtonClicked);

    adjustSize(); // ✅ Let it resize to fit contents
}

EditGeneratedClassWindow::~EditGeneratedClassWindow() {}

void EditGeneratedClassWindow::onGenerateButtonClicked() {
    std::map<std::string, bool> singleUseSetters;
    for (auto it = checkboxes.begin(); it != checkboxes.end(); ++it) {
        singleUseSetters[it.key()] = it.value()->isChecked();
    }

    parser.parse();
    const auto &attributesWithTypes = parser.getAttributesWithTypes();
    const auto &methodMetadata = parser.getMethodMetadata();
    ClassGenerator generator(attributesWithTypes, methodMetadata);
    generator.generateModifiedClass("C:/test/ModifiedClass.cpp", singleUseSetters);

    auto *doneLabel = new QLabel("Modified class has been generated successfully!", this);
    doneLabel->setStyleSheet("QLabel { font-weight: bold; color: #16a34a; }");
    layout->addWidget(doneLabel);
    adjustSize(); // ✅ Adjust size if you want it to expand
}
