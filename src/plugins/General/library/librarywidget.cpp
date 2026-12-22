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
    auto *heading = new QLabel(tr("Music library"), this);
    QFont headingFont = heading->font();
    headingFont.setBold(true);
    headingFont.setPointSizeF(headingFont.pointSizeF() > 0 ? headingFont.pointSizeF() * 1.5 : 18.0);
    heading->setFont(headingFont);
    m_ui->verticalLayout->insertWidget(0, heading);
    m_ui->filterLineEdit->setPlaceholderText(tr("Search music library"));
    auto *toolbar = new QHBoxLayout;
    auto *addButton = new QPushButton(tr("Add to playlist"), this);
    auto *replaceButton = new QPushButton(tr("Replace playlist"), this);
    auto *detailsButton = new QPushButton(tr("Track details"), this);
    toolbar->addWidget(addButton);
    toolbar->addWidget(replaceButton);
    toolbar->addWidget(detailsButton);
    auto *smartButton = new QToolButton(this);
    smartButton->setText(tr("Smart playlists"));
    smartButton->setPopupMode(QToolButton::InstantPopup);
    auto *smartMenu = new QMenu(smartButton);
    const QStringList presets = {tr("Random mix"), tr("Recently modified"), tr("Short tracks")};
    for(int i = 0; i < presets.size(); ++i)
        smartMenu->addAction(presets.at(i), this, [this, i] { m_model->createSmartPlaylist(i, this); });
    smartButton->setMenu(smartMenu);
    toolbar->addWidget(smartButton);
    m_ui->verticalLayout->insertLayout(2, toolbar);
    connect(addButton, &QPushButton::clicked, this, &LibraryWidget::addSelected);
    connect(replaceButton, &QPushButton::clicked, this, &LibraryWidget::replaceSelected);
    connect(detailsButton, &QPushButton::clicked, this, &LibraryWidget::showTrackInformation);
    setStyleSheet(QStringLiteral(
        "QLineEdit,QTreeView { background: palette(base); border: 1px solid palette(mid); border-radius: 7px; }"
        "QLineEdit { padding: 8px; }"
        "QTreeView::item { min-height: 28px; }"
        "QPushButton { padding: 7px 10px; border: 1px solid palette(mid); border-radius: 6px; background: palette(button); }"
        "QPushButton:hover { border-color: palette(highlight); }"));
    auto *expandButton = new QPushButton(tr("Expand all"), this);
    auto *collapseButton = new QPushButton(tr("Collapse all"), this);
    toolbar->addWidget(expandButton);
    toolbar->addWidget(collapseButton);
    connect(expandButton, &QPushButton::clicked, m_ui->treeView, &QTreeView::expandAll);
    connect(collapseButton, &QPushButton::clicked, m_ui->treeView, &QTreeView::collapseAll);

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
