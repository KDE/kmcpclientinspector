# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_subdirectory(icons)

add_library(libkmcpclientinspectorwidgets)
ecm_qt_declare_logging_category(libkmcpclientinspectorwidgets HEADER kmcpclientinspector_widget_debug.h IDENTIFIER KMCPCLIENTINSPECTOR_WIDGET_LOG
    CATEGORY_NAME org.kde.kmcpclientinspector_widget DESCRIPTION "kmcpclientinspector (widget lib)" EXPORT KMCPCLIENTINSPECTOR
)

target_sources(
    libkmcpclientinspectorwidgets
    PRIVATE
        kmcpclientinspectormainwindow.h
        kmcpclientinspectormainwindow.cpp
        kmcpclientinspectorwidgets.qrc
        kmcpclientinspectorcentralwidget.h
        kmcpclientinspectorcentralwidget.cpp
        kmcpclientinspectortabwidget.h
        kmcpclientinspectortabwidget.cpp
        kmcpclientinspectortabpage.h
        kmcpclientinspectortabpage.cpp
        kmcpclientinspectorconfigurewidget.h
        kmcpclientinspectorconfigurewidget.cpp
        libkmcpclientinspectorwidgets_private_export.h
        kmcpclientinspectorserversettingswidget.h
        kmcpclientinspectorserversettingswidget.cpp
        kmcpclientinspectorserverinfowidget.h
        kmcpclientinspectorserverinfowidget.cpp
        configure/kmcpclientinspectorconfiguresettingsdialog.cpp
        configure/kmcpclientinspectorconfiguresettingsdialog.h
        configure/kmcpclientinspectorconfiguremcpserverswidget.cpp
        configure/kmcpclientinspectorconfiguremcpserverswidget.h
        configure/kmcpclientinspectorconfigurebasewidget.h
        configure/kmcpclientinspectorconfigurebasewidget.cpp
        configure/kmcpclientinspectorconfiguregeneralwidget.h
        configure/kmcpclientinspectorconfiguregeneralwidget.cpp
        actions/kmcpclientinspectorpingwidget.h
        actions/kmcpclientinspectorpingwidget.cpp
        actions/kmcpclientinspectorinitializewidget.h
        actions/kmcpclientinspectorinitializewidget.cpp
        actions/kmcpclientinspectoractiontabwidget.h
        actions/kmcpclientinspectoractiontabwidget.cpp
        actions/kmcpclientinspectorlisttoolswidget.cpp
        actions/kmcpclientinspectorlisttoolswidget.h
        actions/kmcpclientinspectortoolssizewidget.h
        actions/kmcpclientinspectortoolssizewidget.cpp
        actions/kmcpclientinspectorcalltoolwidget.h
        actions/kmcpclientinspectorcalltoolwidget.cpp
        actions/kmcpclientinspectortoolargumentswidget.h
        actions/kmcpclientinspectortoolargumentswidget.cpp
        actions/kmcpclientinspectoractiontabpagebase.h
        actions/kmcpclientinspectoractiontabpagebase.cpp
        actions/kmcpclientinspectorresultwidget.h
        actions/kmcpclientinspectorresultwidget.cpp
        actions/kmcpclientinspectorresourcetemplateswidget.cpp
        actions/kmcpclientinspectorresourcetemplateswidget.h
        actions/kmcpclientinspectorlistpromptswidget.h
        actions/kmcpclientinspectorlistpromptswidget.cpp
        actions/kmcpclientinspectorgetpromptwidget.h
        actions/kmcpclientinspectorgetpromptwidget.cpp
        actions/kmcpclientinspectorpromptargumentswidget.h
        actions/kmcpclientinspectorpromptargumentswidget.cpp
        actions/kmcpclientinspectorlistresourceswidget.h
        actions/kmcpclientinspectorlistresourceswidget.cpp
        actions/kmcpclientinspectorreadresourcewidget.h
        actions/kmcpclientinspectorreadresourcewidget.cpp
        actions/kmcpclientinspectorlogwidget.h
        actions/kmcpclientinspectorlogwidget.cpp
        actions/kmcpclientinspectorlogtreewidget.h
        actions/kmcpclientinspectorlogtreewidget.cpp
        actions/kmcpclientinspectorlogsearchwidget.h
        actions/kmcpclientinspectorlogsearchwidget.cpp
        actions/kmcpclientinspectormessagewidget.h
        actions/kmcpclientinspectormessagewidget.cpp
        actions/kmcpclientinspectorservernotificationwidget.h
        actions/kmcpclientinspectorservernotificationwidget.cpp
        actions/kmcpclientinspectorcompletewidget.h
        actions/kmcpclientinspectorcompletewidget.cpp
        actions/kmcpclientinspectorrawrequestwidget.h
        actions/kmcpclientinspectorrawrequestwidget.cpp
        common/kmcpclientinspectorcapabilitywidget.h
        common/kmcpclientinspectorcapabilitywidget.cpp
        common/kmcpclientinspectorrootsutils.h
        common/kmcpclientinspectorrootsutils.cpp
        kmcpclientinspectorconnectbuttonswidget.h
        kmcpclientinspectorconnectbuttonswidget.cpp
        misc/jsonplaintexteditwidget.h
        misc/jsonplaintexteditwidget.cpp
        misc/directioncombobox.h
        misc/directioncombobox.cpp
        misc/mcpservermenu.cpp
        misc/mcpservermenu.h
        misc/kmcpclientinspectorutils.h
        misc/kmcpclientinspectorutils.cpp
        dialogs/kmcpclientinspectorelicitationdialog.h
        dialogs/kmcpclientinspectorelicitationdialog.cpp
        dialogs/kmcpclientinspectorsamplingdialog.h
        dialogs/kmcpclientinspectorsamplingdialog.cpp
        dialogs/kmcpclientinspectorurlelicitationdialog.h
        dialogs/kmcpclientinspectorurlelicitationdialog.cpp
        dialogs/kmcpclientinspectorrootsdialog.h
        dialogs/kmcpclientinspectorrootsdialog.cpp
)
if(COMPILE_WITH_UNITY_CMAKE_SUPPORT)
    set_target_properties(
        libkmcpclientinspectorwidgets
        PROPERTIES
            UNITY_BUILD
                ON
    )
endif()
generate_export_header(libkmcpclientinspectorwidgets BASE_NAME libkmcpclientinspectorwidgets)

target_link_libraries(
    libkmcpclientinspectorwidgets
    Qt::Widgets
    KF6::XmlGui
    KF6::ConfigGui
    KF6::ConfigWidgets
    KF6::NotifyConfig
    KF6::CoreAddons
    KF6::TextAutoGenerateTextMcpProtocolWidgets
    KF6::TextAddonsWidgets
    KF6::TextCustomEditor
    KF6::SyntaxHighlighting
    KF6::ItemViews
    KF6::Notifications
    libkmcpclientinspectorcore
)

kconfig_add_kcfg_files(libkmcpclientinspectorwidgets settings/kmcpclientinspectorglobalconfig.kcfgc)
install(FILES settings/kmcpclientinspectorglobalconfig.kcfg DESTINATION ${KDE_INSTALL_KCFGDIR})

set_target_properties(
    libkmcpclientinspectorwidgets
    PROPERTIES
        OUTPUT_NAME
            kmcpclientinspectorwidgets
        VERSION
            ${KMCPCLIENTINSPECTOR_LIB_VERSION}
        SOVERSION
            ${KMCPCLIENTINSPECTOR_LIB_SOVERSION}
)

install(
    TARGETS
        libkmcpclientinspectorwidgets
        ${KDE_INSTALL_TARGETS_DEFAULT_ARGS}
    LIBRARY
        NAMELINK_SKIP
)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
