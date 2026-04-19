/*
 * This file is part of Crystal Dock.
 * Copyright (C) 2024 Viet Dang (dangvd@gmail.com)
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
#ifndef CRYSTALDOCK_ICON_UTILS_H_
#define CRYSTALDOCK_ICON_UTILS_H_

#include <QFile>
#include <QIcon>

namespace crystaldock {

// Returns a QIcon (not a pre-rasterised QPixmap) so scalable SVG icons can be
// re-rendered at each target dock size instead of scaling one cached raster.
inline QIcon loadIcon(const QString& iconName) {
  // Normally desktop file stores icon as icon name in the icon theme.
  if (QIcon::hasThemeIcon(iconName)) {
    return QIcon::fromTheme(iconName);
  }
  // Snap stores icon name as path to the icon file e.g.
  // /snap/firefox/5134/default256.png. QIcon::isNull returns false as long as
  // it has any filename regardless of whether the file exists, so we filter
  // missing paths ourselves.
  if (!iconName.isEmpty() && QFile::exists(iconName)) {
    return QIcon(iconName);
  }
  return QIcon();
}

}  // namespace crystaldock

#endif  // CRYSTALDOCK_ICON_UTILS_H_
