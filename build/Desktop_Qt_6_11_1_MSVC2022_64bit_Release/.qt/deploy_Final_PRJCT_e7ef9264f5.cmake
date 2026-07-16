include("D:/ConsoleApplication1/Final_PRJCT/build/Desktop_Qt_6_11_1_MSVC2022_64bit_Release/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Final_PRJCT-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/ConsoleApplication1/Final_PRJCT/build/Desktop_Qt_6_11_1_MSVC2022_64bit_Release/Final_PRJCT.exe"
    GENERATE_QT_CONF
)
