# SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

macro(add_kmcpclientinspector_core_unittest _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(${_source} ${_name}.h TEST_NAME ${_name}
        NAME_PREFIX "kmcpclientinspector-widgets-"
        LINK_LIBRARIES Qt::Test libkmcpclientinspectorcore
    )
endmacro()

add_kmcpclientinspector_core_unittest(kmcpclientinspectorcommandlineparsertest.cpp)
#add_kmcpclientinspector_core_unittest(kmcpclientinspectorlogmodeltest.cpp)
add_kmcpclientinspector_core_unittest(kmcpclientinspectorlogexportertest.cpp)
add_kmcpclientinspector_core_unittest(kmcpclientinspectorserverlogmodeltest.cpp)
add_kmcpclientinspector_core_unittest(kmcpclientinspectorserverlogsortfilterproxymodeltest.cpp)
