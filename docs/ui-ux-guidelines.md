# UI/UX Design System

## 1. Visual Style
- **Theme**: Light Mode only (#FFFFFF for background).
- **Accent Color**: Neon Blue (#00A3FF) for active status.
- **Alert Color**: Crimson Red (#FF4B4B) for motion detection.

## 2. Layout
- **Grid System**: 2x2, 3x3, or 4x4 dynamic grid for camera feeds.
- **Sidebar**: Collapsible sidebar for camera list and settings (width: 250px).
- **Spacing**: Use a base unit of 8px (margins: 8, 16, 24).

## 3. Components (QML)
- Use `QtQuick.Controls 2` for Buttons and Sliders.
- Custom `CameraCard`: Should display Name, IP Status, and a "Live" badge.
