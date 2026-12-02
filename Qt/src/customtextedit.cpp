#include "customtextedit.h"

CustomTextEdit::CustomTextEdit(QWidget* parent)
    : QTextEdit(parent)
{
  setStyleSheet("QTextEdit { border: none; }");
}