/*
 * This file is part of Crystal Dock.
 * Copyright (C) 2022 Viet Dang (dangvd@gmail.com)
 *
 * Crystal Dock is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Crystal Dock is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Crystal Dock.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "icon_based_dock_item.h"

#include <cmath>

#include "dock_panel.h"

#include <utils/draw_utils.h>
#include <utils/icon_utils.h>

namespace crystaldock {

IconBasedDockItem::IconBasedDockItem(DockPanel* parent, MultiDockModel* model, const QString& label,
                                     Qt::Orientation orientation, const QString& iconName,
                                     int minSize, int maxSize)
    : DockItem(parent, model, label, orientation, minSize, maxSize),
    iconCache_(maxSize - minSize + 1) {
  setIconName(iconName);
}

IconBasedDockItem::IconBasedDockItem(DockPanel* parent, MultiDockModel* model, const QString& label,
                                     Qt::Orientation orientation, const QIcon& icon,
                                     int minSize, int maxSize)
    : DockItem(parent, model, label, orientation, minSize, maxSize),
    iconCache_(maxSize - minSize + 1) {
  setIcon(icon);
}

void IconBasedDockItem::draw(QPainter* painter) const {
  const auto& icon = getIcon(size_);
  if (!icon.isNull()) {
    painter->drawPixmap(left_, top_, icon);
  } else {  // Fall-back "icon".
    QColor fillColor = model_->backgroundColor();
    fillColor.setAlphaF(kDefaultBackgroundAlpha);
    drawFallbackIcon(left_, top_, size_, model_->borderColor(), fillColor, painter);
  }
}

void IconBasedDockItem::setIcon(const QIcon& icon) {
  icon_ = icon;
  cachedDevicePixelRatio_ = 0.0;
  iconCache_.assign(iconCache_.size(), QPixmap());
}

void IconBasedDockItem::setIconName(const QString& iconName,
    const QString& backupIconName) {
  auto icon = loadIcon(iconName);
  if (icon.isNull() && !backupIconName.isEmpty()) {
    icon = loadIcon(backupIconName);
  }
  if (!icon.isNull()) {
    iconName_ = iconName;
    setIcon(icon);
  }
}

const QPixmap& IconBasedDockItem::getIcon(int size) const {
  ensureIconCache();
  if (size < minSize_) {
    size = minSize_;
  } else if (size > maxSize_) {
    size = maxSize_;
  }
  return iconCache_[size - minSize_];
}

qreal IconBasedDockItem::dockDevicePixelRatio() const {
  return parent_ ? parent_->devicePixelRatioF() : 1.0;
}

void IconBasedDockItem::rebuildIconCache(qreal devicePixelRatio) const {
  // Rasterise at the dock's actual DPR. setIcon() can run before the panel is
  // bound to its final screen, so the first trustworthy DPR may only be known
  // when painting/hit-testing starts.
  for (int size = minSize_; size <= maxSize_; ++size) {
    iconCache_[size - minSize_] = icon_.pixmap(iconBoxForSize(size), devicePixelRatio);
  }
  cachedDevicePixelRatio_ = devicePixelRatio;
}

void IconBasedDockItem::ensureIconCache() const {
  if (icon_.isNull()) {
    return;
  }
  const qreal dpr = dockDevicePixelRatio();
  if (std::abs(cachedDevicePixelRatio_ - dpr) <= 0.001) {
    return;
  }
  rebuildIconCache(dpr);
}

}  // namespace crystaldock
