cmake_minimum_required(VERSION 3.24...4.0.2)

if(BUILD_TESTS)
    find_package(Catch2 REQUIRED)
endif()

project(Vulcant)
project(VulcantTest)

find_package(glm REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(lodepng CONFIG REQUIRED)
find_package(Vulkan REQUIRED)
find_package(unofficial-shaderc CONFIG REQUIRED)
find_package(unofficial-spirv-reflect CONFIG REQUIRED)
find_package(slang CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(imgui REQUIRED)

get_target_property(IMGUI_DIR imgui::imgui INTERFACE_INCLUDE_DIRECTORIES)

set(Wrapper_Files
    "Source/Vulcant/Wrapper/VulcanInstance.cpp"
    "Source/Vulcant/Wrapper/VulcanInstance.h"
    "Source/Vulcant/Wrapper/VulcanDevice.cpp"
    "Source/Vulcant/Wrapper/VulcanDevice.h"
    "Source/Vulcant/Wrapper/VulcanPool.cpp"
    "Source/Vulcant/Wrapper/VulcanPool.h"
    "Source/Vulcant/Wrapper/VulcanComputeCommand.cpp"
    "Source/Vulcant/Wrapper/VulcanComputeCommand.h"
    "Source/Vulcant/Wrapper/Window.cpp"
    "Source/Vulcant/Wrapper/Window.h"
)
source_group("Source/Vulcant/Wrapper" FILES ${Wrapper_Files})

set(WrapperResource_Files
    "Source/Vulcant/Wrapper/Resource/VulcanBuffer.cpp"
    "Source/Vulcant/Wrapper/Resource/VulcanBuffer.h"
    "Source/Vulcant/Wrapper/Resource/VulcanImage.cpp"
    "Source/Vulcant/Wrapper/Resource/VulcanImage.h"
    "Source/Vulcant/Wrapper/Resource/VulcanSet.cpp"
    "Source/Vulcant/Wrapper/Resource/VulcanSet.h"
    "Source/Vulcant/Wrapper/Resource/VulcanResource.h"
)
source_group("Source/Vulcant/Wrapper/Resource" FILES ${WrapperResource_Files})

set(WrapperShader_Files
    "Source/Vulcant/Wrapper/Shader/ShaderBindingDefinition.h"
    "Source/Vulcant/Wrapper/Shader/ShaderCompiler.cpp"
    "Source/Vulcant/Wrapper/Shader/ShaderCompiler.h"
    "Source/Vulcant/Wrapper/Shader/VulcanShader.cpp"
    "Source/Vulcant/Wrapper/Shader/VulcanShader.h"
)
source_group("Source/Vulcant/Wrapper/Shader" FILES ${WrapperShader_Files})

set(WrapperGraphic_Files
    "Source/Vulcant/Wrapper/Graphic/GraphicPipelineGenerator.cpp"
    "Source/Vulcant/Wrapper/Graphic/GraphicPipelineGenerator.h"
    "Source/Vulcant/Wrapper/Graphic/VulcanGraphicPipeline.cpp"
    "Source/Vulcant/Wrapper/Graphic/VulcanGraphicPipeline.h"
    "Source/Vulcant/Wrapper/Graphic/VulcanGraphicCommand.cpp"
    "Source/Vulcant/Wrapper/Graphic/VulcanGraphicCommand.h"
)
source_group("Source/Vulcant/Wrapper/Graphic" FILES ${WrapperGraphic_Files})

set(WrapperHelper_Files
    "Source/Vulcant/Wrapper/Helper/VulcanCommand.cpp"
    "Source/Vulcant/Wrapper/Helper/VulcanCommand.h"
    "Source/Vulcant/Wrapper/Helper/VulcanBarrier.cpp"
    "Source/Vulcant/Wrapper/Helper/VulcanBarrier.h"
    "Source/Vulcant/Wrapper/Helper/VulcanTransfer.cpp"
    "Source/Vulcant/Wrapper/Helper/VulcanTransfer.h"
    "Source/Vulcant/Wrapper/Helper/glwf2VulcantInputValue.cpp"
    "Source/Vulcant/Wrapper/Helper/glwf2VulcantInputValue.h"
    "Source/Vulcant/Wrapper/Helper/VulcanUi.cpp"
    "Source/Vulcant/Wrapper/Helper/VulcanUi.h"
)
source_group("Source/Vulcant/Wrapper/Helper" FILES ${WrapperHelper_Files})

set(Vulcant_Interface
    "Source/Vulcant/Interface/VulcantDevice.h"
    "Source/Vulcant/Interface/VulcantShader.h"
    "Source/Vulcant/Interface/VulcantShader.cpp"
    "Source/Vulcant/Interface/VulcantComputeCommand.h"
    "Source/Vulcant/Interface/VulcantComputeCommand.cpp"
    "Source/Vulcant/Interface/VulcantWindow.h"
    "Source/Vulcant/Interface/VulcantWindow.cpp"
    "Source/Vulcant/Interface/VulcantInputValue.h"
    "Source/Vulcant/Interface/VulcantInput.h"
    "Source/Vulcant/Interface/VulcantInput.cpp"
    "Source/Vulcant/Interface/VulcantUi.h"
    "Source/Vulcant/Interface/VulcantUi.cpp"
)
source_group("Source/Vulcant/Interface" FILES ${Vulcant_Interface})

set(Vulcant_InterfaceResource
    "Source/Vulcant/Interface/Resource/VulcantBuffer.h"
    "Source/Vulcant/Interface/Resource/VulcantBuffer.cpp"
    "Source/Vulcant/Interface/Resource/VulcantBufferType.h"
    "Source/Vulcant/Interface/Resource/VulcantImage.h"
    "Source/Vulcant/Interface/Resource/VulcantImage.cpp"
    "Source/Vulcant/Interface/Resource/VulcantImageFormat.h"
    "Source/Vulcant/Interface/Resource/VulcantImageUsage.h"
    "Source/Vulcant/Interface/Resource/VulcantResource.h"
    "Source/Vulcant/Interface/Resource/VulcantResource.cpp"
    "Source/Vulcant/Interface/Resource/VulcantResourceLayout.h"
    "Source/Vulcant/Interface/Resource/VulcantSet.h"
    "Source/Vulcant/Interface/Resource/VulcantSet.cpp"
)
source_group("Source/Vulcant/Interface/Resource" FILES ${Vulcant_InterfaceResource})

set(Vulcant_InterfaceGraphic
    "Source/Vulcant/Interface/Graphic/VulcantGraphicCommand.h"
    "Source/Vulcant/Interface/Graphic/VulcantGraphicCommand.cpp"
    "Source/Vulcant/Interface/Graphic/VulcantGraphicPipeline.h"
    "Source/Vulcant/Interface/Graphic/VulcantGraphicPipeline.cpp"
    "Source/Vulcant/Interface/Graphic/VulcantRasterizationConfig.h"
    "Source/Vulcant/Interface/Graphic/VulcantRasterizationConfig.cpp"
    "Source/Vulcant/Interface/Graphic/VulcantCullMode.h"
    "Source/Vulcant/Interface/Graphic/VulcantFrontFace.h"
    "Source/Vulcant/Interface/Graphic/VulcantPolygonMode.h"
)
source_group("Source/Vulcant/Interface/Graphic" FILES ${Vulcant_InterfaceGraphic})

set(VulcantV_Files
    "Source/Vulcant/VulcantV/VulcantVDevice.h"
    "Source/Vulcant/VulcantV/VulcantVDevice.cpp"
    "Source/Vulcant/VulcantV/VulcantVShader.h"
    "Source/Vulcant/VulcantV/VulcantVShader.cpp"
    "Source/Vulcant/VulcantV/VulcantVComputeCommand.h"
    "Source/Vulcant/VulcantV/VulcantVComputeCommand.cpp"
    "Source/Vulcant/VulcantV/VulcantVWindow.h"
    "Source/Vulcant/VulcantV/VulcantVWindow.cpp"
    "Source/Vulcant/VulcantV/VulcantVInput.h"
    "Source/Vulcant/VulcantV/VulcantVInput.cpp"
    "Source/Vulcant/VulcantV/VulcantVUi.h"
    "Source/Vulcant/VulcantV/VulcantVUi.cpp"
)
source_group("Source/Vulcant/VulcantV" FILES ${VulcantV_Files})

set(VulcantVResource_Files
    "Source/Vulcant/VulcantV/Resource/VulcantVBuffer.h"
    "Source/Vulcant/VulcantV/Resource/VulcantVBuffer.cpp"
    "Source/Vulcant/VulcantV/Resource/VulcantVImage.h"
    "Source/Vulcant/VulcantV/Resource/VulcantVImage.cpp"
    "Source/Vulcant/VulcantV/Resource/VulcantVSet.h"
    "Source/Vulcant/VulcantV/Resource/VulcantVSet.cpp"
    "Source/Vulcant/VulcantV/Resource/VulcantVResource.h"
)
source_group("Source/Vulcant/VulcantV/Resource" FILES ${VulcantVResource_Files})

set(VulcantVGraphic_Files
    "Source/Vulcant/VulcantV/Graphic/VulcantVGraphicCommand.h"
    "Source/Vulcant/VulcantV/Graphic/VulcantVGraphicCommand.cpp"
    "Source/Vulcant/VulcantV/Graphic/VulcantVGraphicPipeline.h"
    "Source/Vulcant/VulcantV/Graphic/VulcantVGraphicPipeline.cpp"
)
source_group("Source/Vulcant/VulcantV/Graphic" FILES ${VulcantVGraphic_Files})

set(Source_Files
    "Source/testMain.cpp"
)
source_group("Source" FILES ${Source_Files})

set(VULCANT_FILES
    ${Wrapper_Files}
    ${WrapperResource_Files}
    ${WrapperShader_Files}
    ${WrapperGraphic_Files}
    ${WrapperHelper_Files}
    ${Vulcant_Interface}
    ${Vulcant_InterfaceResource}
    ${Vulcant_InterfaceGraphic}
    ${VulcantV_Files}
    ${VulcantVResource_Files}
    ${VulcantVGraphic_Files}
)

set(ALL_FILES
    ${Source_Files}
    ${VULCANT_FILES}
)

############################################################################
############################################################################
############################################################################

if(BUILD_TESTS)
add_executable(VulcantTest
    ${ALL_FILES}
)
set_property(TARGET VulcantTest PROPERTY CXX_STANDARD 23)

target_link_libraries(VulcantTest PRIVATE 
Catch2::Catch2
glm::glm
nlohmann_json::nlohmann_json
lodepng
Vulkan::Vulkan
unofficial::shaderc::shaderc
unofficial::spirv-reflect
slang::slang
glfw
imgui::imgui
)

target_include_directories(VulcantTest PUBLIC 
./Source/
)

set_property( TARGET VulcantTest PROPERTY COMPILE_DEFINITIONS ISTESTPROJECT=1 )

include(CTest)
include(Catch)
catch_discover_tests(VulcantTest)
endif()

add_library(Vulcant ${VULCANT_FILES})
add_library(Vulcant::Vulcant ALIAS Vulcant)
set_property(TARGET Vulcant PROPERTY CXX_STANDARD 23)

target_link_libraries(Vulcant PUBLIC 
glm::glm
nlohmann_json::nlohmann_json
imgui::imgui
)

target_link_libraries(Vulcant PRIVATE 
lodepng
Vulkan::Vulkan
unofficial::shaderc::shaderc
unofficial::spirv-reflect
slang::slang
glfw
)

target_include_directories(Vulcant PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/>
    $<INSTALL_INTERFACE:include>
)

install(TARGETS Vulcant EXPORT VulcantTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)
install(DIRECTORY Source/ DESTINATION include FILES_MATCHING PATTERN "*.h")
install(EXPORT VulcantTargets FILE VulcantTargets.cmake NAMESPACE Vulcant:: DESTINATION share/vulcant)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/VulcantConfig.cmake"
"include(CMakeFindDependencyMacro)\n"
"find_dependency(glm CONFIG)\n"
"find_dependency(nlohmann_json CONFIG)\n"
"find_dependency(imgui CONFIG)\n"
"find_dependency(lodepng CONFIG)\n"
"find_dependency(Vulkan)\n"
"find_dependency(unofficial-shaderc CONFIG)\n"
"find_dependency(unofficial-spirv-reflect CONFIG)\n"
"find_dependency(slang CONFIG)\n"
"find_dependency(glfw3 CONFIG)\n"
"include(\"\${CMAKE_CURRENT_LIST_DIR}/VulcantTargets.cmake\")\n"
"if(EXISTS \"\${CMAKE_CURRENT_LIST_DIR}/VulcantToolkitTargets.cmake\")\n"
"    include(\"\${CMAKE_CURRENT_LIST_DIR}/VulcantToolkitTargets.cmake\")\n"
"    if(TARGET Vulcant::VulcantToolkit AND NOT TARGET VulcantToolkit)\n"
"        add_library(VulcantToolkit ALIAS Vulcant::VulcantToolkit)\n"
"    endif()\n"
"endif()\n"
)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/VulcantConfig.cmake" DESTINATION share/vulcant)