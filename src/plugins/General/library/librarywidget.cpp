/***************************************************************************
 *   Copyright (C) 2020-2026 by Ilya Kotov                                 *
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

#include <QSettings>
#include <QShortcut>
#include <QLocale>
#include <QMenu>
#include <QContextMenuEvent>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QTimer>
#include <QToolButton>
#include <qmmp/qmmp.h>
#include "librarymodel.h"
#include "ui_librarywidget.h"
#include "librarywidget.h"

LibraryWidget::LibraryWidget(bool dialog, QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::LibraryWidget)
{
    m_ui->setupUi(this);
    m_model = new LibraryModel(this);
    m_ui->treeView->setModel(m_model);
    m_ui->treeView->setAlternatingRowColors(true);
    m_ui->treeView->setUniformRowHeights(true);
    m_ui->verticalLayout->setContentsMargins(12, 12, 12, 12);
    m_ui->verticalLayout->setSpacing(10);
    const bool cs = QLocale().language() == QLocale::Czech;
    auto *heading = new QLabel(cs ? QStringLiteral("Knihovna médií") : tr("Music library"), this);
    QFont title = heading->font();
    title.setBold(true);
    title.setPointSizeF(title.pointSizeF() > 0 ? 1.35 * title.pointSizeF() : 16);
    heading->setFont(title);
    m_ui->verticalLayout->insertWidget(0, heading);
    auto *tree = m_ui->treeView;
    tree->setIndentation(18);
    tree->setTextElideMode(Qt::ElideRight);
    tree->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    auto *search = m_ui->filterLineEdit;
    search->setPlaceholderText(cs ? QStringLiteral("Hledat v knihovně…") : tr("Search music library"));
    search->addAction(QIcon::fromTheme(QStringLiteral("edit-find")), QLineEdit::LeadingPosition);
    auto *toolbar = new QHBoxLayout;
    auto *add = new QPushButton(cs ? QStringLiteral("+ Přidat") : tr("+ Add"), this);
    add->setObjectName(QStringLiteral("libraryAdd"));
    add->setToolTip(tr("Add to playlist"));
    connect(add, &QPushButton::clicked, this, &LibraryWidget::addSelected);
    toolbar->addWidget(add);
    auto *mix = new QPushButton(cs ? QStringLiteral("Výběry") : tr("Mixes"), this);
    auto *presets = new QMenu(mix);
    const QStringList names = cs ? QStringList{QStringLiteral("Náhodný mix"), QStringLiteral("Nedávno změněné"), QStringLiteral("Krátké skladby")}
                                 : QStringList{tr("Random mix"), tr("Recently modified"), tr("Short tracks")};
    for(int i = 0; i < names.size(); ++i)
        presets->addAction(names.at(i), this, [this, i] { m_model->createSmartPlaylist(i, this); });
    mix->setMenu(presets);
    toolbar->addWidget(mix);
    auto *more = new QToolButton(this);
    more->setText(QStringLiteral("•••"));
    more->setToolTip(cs ? QStringLiteral("Další možnosti") : tr("More actions"));
    more->setAccessibleName(more->toolTip());
    more->setPopupMode(QToolButton::InstantPopup);
    toolbar->addWidget(more);
    m_ui->verticalLayout->insertLayout(2, toolbar);
    setStyleSheet(QStringLiteral(
        "QLineEdit,QTreeView { background: palette(base); color: palette(text); border: 1px solid palette(mid); border-radius: 9px;"
        " selection-background-color: palette(highlight); selection-color: palette(highlighted-text); }"
        "QLineEdit { padding: 8px; } QLineEdit:focus { border-color: palette(link); }"
        "QTreeView { alternate-background-color: palette(alternate-base); padding: 3px; }"
        "QTreeView::item { min-height: 32px; padding: 2px; }"
        "QTreeView::item:hover:!selected { background: palette(button); color: palette(button-text); }"
        "QTreeView::item:selected { background: palette(highlight); color: palette(highlighted-text); }"
        "QPushButton,QToolButton { padding: 7px; color: palette(button-text); border: 1px solid palette(mid); border-radius: 7px; background: palette(button); }"
        "QPushButton#libraryAdd { background: palette(highlight); color: palette(highlighted-text); font-weight: bold; }"
        "QPushButton:hover,QToolButton:hover,QPushButton:focus { border-color: palette(link); }"));

    if(dialog)
    {
        setWindowFlags(Qt::Dialog);
        setAttribute(Qt::WA_DeleteOnClose);
        setAttribute(Qt::WA_QuitOnClose, false);
    }
    else
    {
        m_ui->buttonBox->hide();
    }

    m_menu = new QMenu(this);
    m_menu->addAction(QIcon::fromTheme(u"list-add"_s), tr("&Add to Playlist"), this, &LibraryWidget::addSelected);
    m_menu->addAction(QIcon::fromTheme(u"media-eject"_s), tr("Replace Playlist"), this, &LibraryWidget::replaceSelected);
    m_menu->addAction(QIcon::fromTheme(u"dialog-information"_s), tr("&View Track Details"), this, &LibraryWidget::showTrackInformation);
    m_menu->addSeparator();
    m_filterAction = m_menu->addAction(tr("Quick Search"), m_ui->filterLineEdit, &QLineEdit::setVisible);
    m_menu->addAction(tr("&Library Information"), this, &LibraryWidget::showLibraryInformation);
    m_filterAction->setCheckable(true);
    m_menu->addSeparator();
    m_menu->addAction(cs ? QStringLiteral("Rozbalit vše") : tr("Expand all"), tree, &QTreeView::expandAll);
    m_menu->addAction(cs ? QStringLiteral("Sbalit vše") : tr("Collapse all"), tree, &QTreeView::collapseAll);
    more->setMenu(m_menu);
    auto *find = new QShortcut(QKeySequence(QKeySequence::Find), this);
    find->setContext(Qt::WidgetWithChildrenShortcut);
    connect(find, &QShortcut::activated, this, [this, search] {
        m_filterAction->setChecked(true);
        search->show();
        search->setFocus();
        search->selectAll();
    });

    QSettings settings;
    m_filterAction->setChecked(settings.value(u"Library/quick_search_visible"_s, true).toBool());
    m_ui->filterLineEdit->setVisible(m_filterAction->isChecked());
    if(dialog)
        restoreGeometry(settings.value(u"Library/geometry"_s).toByteArray());
}

LibraryWidget::~LibraryWidget()
{
    QSettings settings;
    settings.setValue(u"Library/quick_search_visible"_s, m_filterAction->isChecked());

    delete m_ui;
}

void LibraryWidget::refresh()
{
    m_ui->filterLineEdit->clear();
    m_model->refresh();
}

void LibraryWidget::setBusyMode(bool enabled)
{
    if(m_busyIndicator)
    {
        delete m_busyIndicator;
        m_busyIndicator = nullptr;
    }

    if(enabled)
    {
        m_busyIndicator = new QLabel(tr("Scanning directories..."), this);
        m_busyIndicator->setFrameShape(QFrame::Box);
        m_busyIndicator->resize(m_busyIndicator->sizeHint());
        m_busyIndicator->move(width() / 2 - m_busyIndicator->width() / 2 , height() / 2 - m_busyIndicator->height() / 2);
        m_busyIndicator->setAutoFillBackground(true);
        m_busyIndicator->show();

        m_ui->treeView->setEnabled(false);
        m_ui->filterLineEdit->setEnabled(false);
    }
    else
    {
        m_ui->treeView->setEnabled(true);
        m_ui->filterLineEdit->setEnabled(true);
    }
}

void LibraryWidget::closeEvent(QCloseEvent *)
{
    if(isWindow())
    {
        QSettings settings;
        settings.setValue(u"Library/geometry"_s, saveGeometry());
    }
}

void LibraryWidget::contextMenuEvent(QContextMenuEvent *e)
{
    m_menu->exec(mapToGlobal(e->pos()));
}

void LibraryWidget::on_filterLineEdit_textChanged(const QString &text)
{
    Q_UNUSED(text);
    if (!m_searchTimer) {
        m_searchTimer = new QTimer(this);
        m_searchTimer->setSingleShot(true);
        connect(m_searchTimer, &QTimer::timeout, this, [this] {
            m_model->setFilter(m_ui->filterLineEdit->text());
            m_model->refresh();
            if(m_model->rowCount() <= 4)
                m_ui->treeView->expandAll();
        });
    }
    m_searchTimer->start(180);
}

void LibraryWidget::addSelected()
{
    m_model->add(m_ui->treeView->selectionModel()->selectedIndexes());
}

void LibraryWidget::replaceSelected()
{
    m_model->replace(m_ui->treeView->selectionModel()->selectedIndexes());
}

void LibraryWidget::showTrackInformation()
{
    m_model->showTrackInformation(m_ui->treeView->selectionModel()->selectedIndexes(), qApp->activeWindow());
}

void LibraryWidget::showLibraryInformation()
{
    m_model->showLibraryInformation(qApp->activeWindow());
}
