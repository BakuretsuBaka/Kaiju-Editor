// This file is part of qAccordion. An Accordion widget for Qt
// Copyright © 2015, 2017 Christian Rapp <0x2a at posteo dot org>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include <QAbstractScrollArea>
#include <QCoreApplication>
#include <QPainter>
#include <QVariantAnimation>
#include <cmath>
#include "contentpane.h"
#include "../icons/arrow.h"
#include "../../color.h"
#include "../infodialog.h"
#include "../../appearance.h"

ContentPane::ContentPane(QString header, QWidget *parent) : QWidget(parent)
{
    this->content = nullptr;

    this->initDefaults(std::move(header));
}

ContentPane::ContentPane(QString header, QFrame *content, QWidget *parent)
    : content(content), QWidget(parent)
{
    this->initDefaults(std::move(header));
}

bool ContentPane::getActive() { return this->active; }

QFrame *ContentPane::getContentFrame() { return this->content; }

void ContentPane::setContentFrame(QFrame *content)
{
    this->container->layout()->removeWidget(this->content);
    if (this->content != nullptr) {
        delete (this->content);
    }
    this->content = content;
    dynamic_cast<QVBoxLayout *>(this->container->layout())
        ->insertWidget(0, this->content);
}

int ContentPane::getMaximumHeight() { return this->container->maximumHeight(); }

void ContentPane::setMaximumHeight(int maxHeight)
{
    this->containerAnimationMaxHeight = maxHeight;

    if (this->getActive()) {
        this->container->setMaximumHeight(this->containerAnimationMaxHeight);
    }
    this->openAnimation->setEndValue(this->containerAnimationMaxHeight);
    this->closeAnimation->setStartValue(this->containerAnimationMaxHeight);
}

void ContentPane::setTrigger(ClickableFrame::TRIGGER tr)
{
    this->header->setTrigger(tr);
}

ClickableFrame::TRIGGER ContentPane::getTrigger()
{
    return this->header->getTrigger();
}

void ContentPane::setHeader(QString header)
{
    this->header->setHeader(std::move(header));
}

QString ContentPane::getHeader() { return this->header->getHeader(); }

void ContentPane::setHeaderIconActive(const QString &icon)
{
    QPixmap pic(icon);
    if (!pic.isNull()) {
        this->headerIconActive = pic;
        if (this->getActive()) {
            this->header->setIcon(this->headerIconActive);
        }
    }
}

void ContentPane::setHeaderIconActive(const QPixmap &icon)
{
    if (!icon.isNull()) {
        this->headerIconActive = icon;
        if (this->getActive()) {
            this->header->setIcon(this->headerIconActive);
        }
    }
}

QPixmap ContentPane::getHeaderIconActive() { return this->headerIconActive; }

void ContentPane::setHeaderIconInActive(const QString &icon)
{
    QPixmap pic(icon);
    if (!pic.isNull()) {
        this->headerIconInActive = pic;
        if (!this->getActive()) {
            this->header->setIcon(this->headerIconInActive);
        }
    }
}

void ContentPane::setHeaderIconInActive(const QPixmap &icon)
{
    if (!icon.isNull()) {
        this->headerIconInActive = icon;
        if (!this->getActive()) {
            this->header->setIcon(this->headerIconInActive);
        }
    }
}

QPixmap ContentPane::getHeaderIconInActive() { return this->headerIconInActive; }

void ContentPane::setHeaderTooltip(const QString &tooltip)
{
    this->header->info()->setToolTip(tooltip);
    this->header->info()->show();
}

QString ContentPane::getHeaderTooltip() { return this->header->toolTip(); }

void ContentPane::setHeaderInfoDialog(QString content, QString title, int minWidth) {
    InfoDialog *infodialog = new InfoDialog(this);
    infodialog->setWindowTitle(title);
    infodialog->addHtml(content, minWidth);

    connect(this->header->info(), &QAbstractButton::clicked, infodialog, &InfoDialog::show);
}

void ContentPane::setVisibleIconVisibility(bool value) {
    if (value) {
        this->header->visibleIcon()->show();
    } else {
        this->header->visibleIcon()->hide();
    }
}

void ContentPane::setDarkMode(bool value) {
    _dark = value;
    this->header->setDarkMode(value);
    recolorArrows();
}

void ContentPane::recolorArrows() {
    Arrow arrow(_dark ? Color::MAIN : Color::LIGHT);
    this->setHeaderIconActive(arrow.down());
    this->setHeaderIconInActive(arrow.right());
}

void ContentPane::setHeaderStylesheet(QString stylesheet)
{
    this->header->setNormalStylesheet(std::move(stylesheet));
}

QString ContentPane::getHeaderStylesheet()
{
    return this->header->getNormalStylesheet();
}

void ContentPane::setHeaderHoverStylesheet(QString stylesheet)
{
    this->header->setHoverStylesheet(std::move(stylesheet));
}

QString ContentPane::getHeaderHoverStylesheet()
{
    return this->header->getHoverStylesheet();
}

void ContentPane::setHeaderFrameStyle(int style)
{
    this->header->setFrameStyle(style);
}

int ContentPane::getHeaderFrameStyle() { return this->header->frameStyle(); }

void ContentPane::setContainerFrameStyle(int style)
{
    this->container->setFrameStyle(style);
}

int ContentPane::getContainerFrameStyle()
{
    return this->container->frameStyle();
}

void ContentPane::openContentPane()
{
    if (this->getActive()) {
        return;
    }
    this->header->setIcon(this->headerIconActive);
    this->active = true;
    this->slide(true);
}

void ContentPane::closeContentPane()
{
    if (!this->getActive()) {
        return;
    }
    this->header->setIcon(this->headerIconInActive);
    this->active = false;
    this->slide(false);
}

std::function<void(bool)> ContentPane::slideListener;

namespace {
    // Slides running at the moment; one may start before another has finished.
    int sliding = 0;

    // Shows a group sliding open or shut, drawn over the page from a picture of each end.
    // Each frame only copies parts of the two pictures, so it stays smooth.
    class SlideOverlay : public QWidget {
        public:
            SlideOverlay(QWidget *viewport, const QPixmap &opened, const QPixmap &closed, int top, int distance, bool opening)
                    : QWidget(viewport), _opened(opened), _closed(closed), _top(top), _distance(distance) {
                setObjectName("slide");
                setAttribute(Qt::WA_TransparentForMouseEvents);
                setAttribute(Qt::WA_OpaquePaintEvent);
                // Only what is below the group's header moves, so only that is repainted.
                setGeometry(0, top, viewport->width(), viewport->height() - top);
                _offset = opening ? 0 : distance;
                QVariantAnimation *animation = new QVariantAnimation(this);
                animation->setDuration(200);
                animation->setEasingCurve(QEasingCurve::OutCubic);
                animation->setStartValue(_offset);
                animation->setEndValue(opening ? double(distance) : 0.0);
                QObject::connect(animation, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
                    _offset = value.toDouble();
                    update();
                });
                QObject::connect(animation, &QVariantAnimation::finished, this, &QObject::deleteLater);
                if (sliding++ == 0 && ContentPane::slideListener) {
                    ContentPane::slideListener(true);
                }
                show();
                raise();
                animation->start();
            }

            ~SlideOverlay() override {
                if (--sliding == 0 && ContentPane::slideListener) {
                    ContentPane::slideListener(false);
                }
            }

        protected:
            void paintEvent(QPaintEvent *) override {
                QPainter painter(this);
                const qreal ratio = _opened.devicePixelRatio();
                const qreal offset = std::round(_offset * ratio) / ratio;
                auto copy = [&](const QPixmap &picture, qreal from, qreal to, qreal height) {
                    if (height > 0) {
                        painter.drawPixmap(QRectF(0, to, width(), height), picture,
                                           QRectF(0, from * ratio, width() * ratio, height * ratio));
                    }
                };
                // As much of the group as has appeared.
                copy(_opened, _top, 0, qMin<qreal>(height(), offset));
                // What follows the group, moved down by the same amount.
                copy(_closed, _top, offset, height() - offset);
            }

        private:
            QPixmap _opened;
            QPixmap _closed;
            int _top;
            int _distance;
            qreal _offset;
    };
}

void ContentPane::slide(bool open) {
    delete this->overlay;
    QAbstractScrollArea *area = nullptr;
    for (QWidget *parent = parentWidget(); parent != nullptr && area == nullptr; parent = parent->parentWidget()) {
        area = qobject_cast<QAbstractScrollArea*>(parent);
    }
    QPropertyAnimation *resizing = open ? this->openAnimation.get() : this->closeAnimation.get();
    if (area == nullptr || !isVisible() || !window()->isVisible()) {
        resizing->start();
        return;
    }
    QWidget *viewport = area->viewport();
    const QSize size = viewport->size();
    const int top = this->container->mapTo(viewport, QPoint()).y();
    const int before = this->container->height();
    const QPixmap old = area->grab(viewport->geometry());
    resizing->start();
    // Lay the page out now, so that it can be pictured as it will be.
    for (int pass = 0; pass < 4; pass++) {
        QCoreApplication::sendPostedEvents(nullptr, QEvent::LayoutRequest);
    }
    const int distance = std::abs(this->container->height() - before);
    // If the page scrolled or changed width meanwhile the pictures would not line up.
    if (distance == 0 || viewport->size() != size || this->container->mapTo(viewport, QPoint()).y() != top
            || top < 0 || top >= size.height()) {
        return;
    }
    const QPixmap now = area->grab(viewport->geometry());
    this->overlay = new SlideOverlay(viewport, open ? now : old, open ? old : now, top,
                                     qMin(distance, size.height() - top), open);
}

ClickableFrame *ContentPane::clickableFrame() {
    return this->header;
}

void ContentPane::initDefaults(QString header)
{
    this->active = false;

    this->headerFrameStyle = QFrame::Shape::StyledPanel | QFrame::Shadow::Raised;
    this->contentPaneFrameStyle =
        QFrame::Shape::StyledPanel | QFrame::Shadow::Plain;
    this->containerAnimationMaxHeight = 150;
    // TODO: Why do I need to set the vertial policy to Maximum? from the api
    // documentation Minimum would make more sens :/
    this->setSizePolicy(QSizePolicy::Policy::Preferred,
                        QSizePolicy::Policy::Maximum);

    this->setLayout(new QVBoxLayout());
    this->layout()->setSpacing(1);
    this->layout()->setContentsMargins(QMargins());

    this->initHeaderFrame(std::move(header));
    this->initContainerContentFrame();
    this->initAnimations();
}

void ContentPane::initHeaderFrame(QString header)
{
    this->header = new ClickableFrame(std::move(header));
    this->header->setFrameStyle(this->headerFrameStyle);
    // init the icons

    Arrow *arrow = new Arrow();
    this->setHeaderIconActive(arrow->down());
    this->setHeaderIconInActive(arrow->right());
    this->layout()->addWidget(this->header);

    Appearance::follow(this, [this]() { recolorArrows(); });
    QObject::connect(this->header, &ClickableFrame::triggered, this,
                     &ContentPane::headerTriggered);
    QObject::connect(this->header->visibleIcon(), &QAbstractButton::toggled, this, &ContentPane::visibilityToggled);
    QObject::connect(this->header->visibleIcon(), &QCheckBox::stateChanged, this, &ContentPane::visibilityStateChanged);

    delete arrow;
}

void ContentPane::initContainerContentFrame()
{
    this->container = new QFrame();
    this->container->setLayout(new QVBoxLayout());
    this->container->setFrameStyle(this->contentPaneFrameStyle);
    this->container->setMaximumHeight(0);
    this->container->setSizePolicy(QSizePolicy::Policy::Preferred,
                                   QSizePolicy::Policy::Preferred);
    this->layout()->addWidget(this->container);

    if (this->content == nullptr) {
        this->content = new QFrame();
    }

    this->container->layout()->addWidget(this->content);
    this->container->layout()->setSpacing(0);
    this->container->layout()->setContentsMargins(QMargins());
}

void ContentPane::initAnimations()
{
    this->openAnimation = std::make_unique<QPropertyAnimation>();
    this->closeAnimation = std::make_unique<QPropertyAnimation>();
    // TODO: Currently these animations only animate maximumHeight. This leads to
    // different behaviour depending on whether the Accordion Widget is placed
    // inside a QScollWidget or not. Maybe we also need to animate minimumHeight
    // as well to get the same effect.
    // TODO: Lots of boilerplate code here
    this->openAnimation->setTargetObject(this->container);
    this->openAnimation->setPropertyName("maximumHeight");
    this->closeAnimation->setTargetObject(this->container);
    this->closeAnimation->setPropertyName("maximumHeight");

    // The height changes at once. Animating it would lay out and repaint the whole page on
    // every frame, which stutters; the movement is drawn from two pictures instead (slide).
    this->openAnimation->setDuration(0);
    this->closeAnimation->setDuration(0);
    this->openAnimation->setStartValue(0);
    this->closeAnimation->setStartValue(this->containerAnimationMaxHeight);
    this->openAnimation->setEndValue(this->containerAnimationMaxHeight);
    this->closeAnimation->setEndValue(0);
    this->openAnimation->setEasingCurve(
        QEasingCurve(QEasingCurve::Type::Linear));
    this->closeAnimation->setEasingCurve(
        QEasingCurve(QEasingCurve::Type::Linear));
}

void ContentPane::headerTriggered(QPoint pos)
{
    emit this->clicked();
}

void ContentPane::setIconVisibility(bool visible) {
    this->header->visibleIcon()->setChecked(visible);
    this->header->toggleVisibility(visible);
}

void ContentPane::setIconState(Qt::CheckState state) {
    this->header->visibleIcon()->setCheckState(state);
    this->header->changeVisibilityState(state);
}

void ContentPane::paintEvent(QPaintEvent *event)
{
    QStyleOption o;
    o.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &o, &p, this);
}
