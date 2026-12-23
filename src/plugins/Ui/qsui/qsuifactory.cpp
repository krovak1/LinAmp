/***************************************************************************
 *   Copyright (C) 2011-2026 by Ilya Kotov                                 *
 *   forkotov02@ya.ru                                                      *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.         *
 ***************************************************************************/

#include <QtPlugin>
#include <QApplication>
#include <QSettings>
#include <QPalette>
#include <QColor>
#include <QMessageBox>
#include <qmmp/qmmpsettings.h>
#include "qsuimainwindow.h"
#include "aboutqsuidialog.h"
#include "qsuifactory.h"

UiProperties QSUiFactory::properties() const
{
    UiProperties props;
    props.hasAbout = true;
    props.name = tr("Simple User Interface");
    props.shortName = "qsui"_L1;
    return props;
}

QObject *QSUiFactory::QSUiFactory::create()
{
    QmmpSettings::instance()->readEqSettings(EqSettings::EQ_BANDS_15);
    // Set roles before creating custom painters, plugin dialogs and popup menus.
    const bool pearl = QSettings().value(QStringLiteral("Simple/linamp_theme")).toString() == QStringLiteral("mussel");
    QApplication::setStyle(QStringLiteral("Fusion"));
    QPalette palette;
    auto apply = [&](QPalette::ColorRole role, const char *night, const char *day) {
        palette.setColor(role, QColor(QString::fromLatin1(pearl ? day : night)));
    };
    apply(QPalette::Window, "#101521", "#f4f2f8");
    apply(QPalette::WindowText, "#f1f5ff", "#1c1e35");
    apply(QPalette::Base, "#121a29", "#ffffff");
    apply(QPalette::AlternateBase, "#1b2639", "#f2f0fa");
    apply(QPalette::Text, "#f1f5ff", "#1c1e35");
    apply(QPalette::Button, "#24334a", "#ece9f4");
    apply(QPalette::ButtonText, "#f1f5ff", "#1c1e35");
    apply(QPalette::Highlight, "#205764", "#dddafa");
    apply(QPalette::HighlightedText, "#ffffff", "#191934");
    apply(QPalette::PlaceholderText, "#aebed4", "#5e5878");
    apply(QPalette::ToolTipBase, "#26334b", "#ffffff");
    apply(QPalette::ToolTipText, "#ffffff", "#171932");
    apply(QPalette::BrightText, "#ffffff", "#161630");
    apply(QPalette::Light, "#465974", "#ffffff");
    apply(QPalette::Midlight, "#34455d", "#ece9f4");
    apply(QPalette::Mid, "#465974", "#bcb6d2");
    apply(QPalette::Dark, "#0c111d", "#807997");
    apply(QPalette::Shadow, "#060912", "#56506e");
    apply(QPalette::Link, "#78f3da", "#344897");
    apply(QPalette::LinkVisited, "#d2baff", "#673782");
    for(auto role : { QPalette::Text, QPalette::WindowText, QPalette::ButtonText })
        palette.setColor(QPalette::Disabled, role, QColor(pearl ? QStringLiteral("#686380") : QStringLiteral("#a2afc5")));
    QApplication::setPalette(palette);
    return new QSUiMainWindow();
}

void QSUiFactory::showAbout(QWidget *parent)
{
    AboutQSUIDialog about(parent);
    about.exec();
}

QString QSUiFactory::translation() const
{
    return QLatin1String(":/qsui_plugin_");
}
