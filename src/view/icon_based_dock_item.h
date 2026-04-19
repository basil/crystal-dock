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

#ifndef CRYSTALDOCK_ICON_BASED_DOCK_ITEM_H_
#define CRYSTALDOCK_ICON_BASED_DOCK_ITEM_H_

#include <vector>

#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QString>
#include <Qt>

#include "dock_item.h"

namespace crystaldock {

// Base class for icon-based dock items, such as launchers and pager icons.
class IconBasedDockItem : public DockItem {
 public:
  IconBasedDockItem(DockPanel* parent, MultiDockModel* model, const QString& label,
                    Qt::Orientation orientation, const QString& iconName, int minSize, int maxSize);
  IconBasedDockItem(DockPanel* parent, MultiDockModel* model, const QString& label,
                    Qt::Orientation orientation, const QIcon& icon, int minSize, int maxSize);
  virtual ~IconBasedDockItem() {}

  int getWidthForSize(int size) const override {
    return iconBoxForSize(size).width();
  }

  int getHeightForSize(int size) const override {
    return iconBoxForSize(size).height();
  }

  void draw(QPainter* painter) const override;

  // Sets the icon on the fly.
  void setIcon(const QIcon& icon);
  void setIcon(const QPixmap& pixmap) { setIcon(QIcon(pixmap)); }
  void setIconName(const QString& iconName, const QString& backupIconName = "");
  const QPixmap& getIcon(int size) const;
  QString getIconName() const { return iconName_; }

 protected:
  // Layout reads from this logical box; the cached pixmap is rasterised to fit
  // it. Subclasses with non-square aspect should override this.
  virtual QSize iconBoxForSize(int size) const { return QSize(size, size); }

 private:
  qreal dockDevicePixelRatio() const;
  void rebuildIconCache(qreal devicePixelRatio) const;
  void ensureIconCache() const;

  mutable std::vector<QPixmap> iconCache_;
  QString iconName_;
  QIcon icon_;
  mutable qreal cachedDevicePixelRatio_ = 0.0;

  friend class DockPanel;
};

}  // namespace crystaldock

#endif  // CRYSTALDOCK_ICON_BASED_DOCK_ITEM_H_
