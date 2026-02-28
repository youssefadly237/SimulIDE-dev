/***************************************************************************
 *   Copyright (C) 2025 by SimulIDE Team                                   *
 *                                                                         *
 ***( see copyright.txt file at root folder )*******************************/

#pragma once

#include <QObject>
#include <QColor>
#include <QIcon>
#include <QTimer>

enum class Theme { Light, Dark, System };

class ThemeManager : public QObject
{
    Q_OBJECT

public:
    static ThemeManager* self();

    void setTheme( Theme theme );
    Theme theme() const { return m_currentTheme; }
    bool isDark() const { return m_isDark; }

    QIcon   icon( const QString& name ) const;
    QString iconPath( const QString& path ) const;

    QColor canvasBg()  const { return m_isDark ? QColor("#1e1e1e") : QColor("#ffffff"); }
    QColor gridColor() const { return m_isDark ? QColor("#3d3d3d") : QColor("#cccccc"); }
    QColor textColor() const { return m_isDark ? QColor("#e0e0e0") : QColor("#000000"); }

signals:
    void themeChanged( bool isDark );

private slots:
    void checkSystemTheme();

private:
    explicit ThemeManager( QObject* parent = nullptr );
    void applyStyleSheet();
    void detectSystemTheme();
    void startMonitoring();
    void stopMonitoring();

    Theme m_currentTheme = Theme::Light;
    bool  m_isDark = false;
    static ThemeManager* m_pSelf;
    QTimer* m_monitorTimer = nullptr;
};
