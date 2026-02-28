/***************************************************************************
 *   Copyright (C) 2025 by SimulIDE Team                                   *
 *                                                                         *
 ***( see copyright.txt file at root folder )*******************************/

#include <QApplication>
#include <QFile>
#include <QStyleHints>
#include <QPalette>

#include "thememanager.h"

ThemeManager* ThemeManager::m_pSelf = nullptr;

ThemeManager* ThemeManager::self()
{
    if( !m_pSelf ) m_pSelf = new ThemeManager();
    return m_pSelf;
}

ThemeManager::ThemeManager( QObject* parent )
    : QObject( parent )
{
}

void ThemeManager::setTheme( Theme theme )
{
    bool changed = (m_currentTheme != theme);
    m_currentTheme = theme;

    if( theme == Theme::System ){
        detectSystemTheme();
        startMonitoring();
    }else{
        stopMonitoring();
        m_isDark = (theme == Theme::Dark);
    }
    applyStyleSheet();

    if( changed ) emit themeChanged( m_isDark );
}

void ThemeManager::detectSystemTheme()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    m_isDark = (qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark);
#else
    QColor bg = qApp->palette().color( QPalette::Window );
    m_isDark = (bg.lightness() < 128);
#endif
}

void ThemeManager::applyStyleSheet()
{
    QString qssPath = m_isDark ? ":/themes/dark.qss" : ":/themes/light.qss";

    QFile file( qssPath );
    if( file.open( QFile::ReadOnly ) )
    {
        qApp->setStyleSheet( QString::fromUtf8( file.readAll() ) );
        file.close();
    }
    else qApp->setStyleSheet("");
}

QIcon ThemeManager::icon( const QString& name ) const
{
    if( name.contains('/') || name.startsWith(":/") )
        return QIcon( iconPath( name ) );

    if( m_isDark )
    {
        QString darkPath = ":/icons/dark/mainwindow/" + name;
        if( QFile::exists( darkPath ) ) return QIcon( darkPath );
    }
    return QIcon( ":/" + name );
}

QString ThemeManager::iconPath( const QString& path ) const
{
    if( !path.contains('/') && !path.startsWith(":/") )
    {
        if( m_isDark )
        {
            QString darkPath = ":/icons/dark/components/" + path;
            if( QFile::exists( darkPath ) ) return darkPath;
        }
        return ":/" + path;
    }
    if( !m_isDark ) return path;

    QString darkPath = path;
    if     ( path.contains(":/icons/")  && !path.contains("/dark/") ) darkPath.replace(":/icons/",  ":/icons/dark/");
    else if( path.contains("src/icons/") && !path.contains("/dark/") ) darkPath.replace("src/icons/", "src/icons/dark/");

    if( QFile::exists( darkPath ) ) return darkPath;
    return path;
}

void ThemeManager::startMonitoring()
{
    if( !m_monitorTimer )
    {
        m_monitorTimer = new QTimer( this );
        connect( m_monitorTimer, &QTimer::timeout, this, &ThemeManager::checkSystemTheme );
    }
    m_monitorTimer->start( 2000 );
}

void ThemeManager::stopMonitoring()
{
    if( m_monitorTimer ) m_monitorTimer->stop();
}

void ThemeManager::checkSystemTheme()
{
    if( m_currentTheme != Theme::System ) return;

    bool wasDark = m_isDark;
    detectSystemTheme();

    if( m_isDark != wasDark )
    {
        applyStyleSheet();
        emit themeChanged( m_isDark );
    }
}
