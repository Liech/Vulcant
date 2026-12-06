cmake_minimum_required(VERSION 3.24...4.0.2)
project(VulcantG)



set(VulcantG_Wrapper_Files
    "VulcantG/Wrapper/VulcanDevice.h"
    "VulcantG/Wrapper/VulcanDevice.cpp"
    "VulcantG/Wrapper/VulcanShader.h"
    "VulcantG/Wrapper/VulcanShader.cpp"
    "VulcantG/Wrapper/VulcanComputeCommand.h"
    "VulcantG/Wrapper/VulcanComputeCommand.cpp"
    "VulcantG/Wrapper/VulcanCompositor.h"
    "VulcantG/Wrapper/VulcanCompositor.cpp"
    "VulcantG/Wrapper/VulcanNode.h"
    "VulcantG/Wrapper/VulcanNode.cpp"
    "VulcantG/Wrapper/bufferTransfer.glsl"
    "VulcantG/Wrapper/godot2VulcantInputValue.h"
    "VulcantG/Wrapper/godot2VulcantInputValue.cpp"
    "VulcantG/Wrapper/VulcanUi.h"
    "VulcantG/Wrapper/VulcanUi.cpp"
)
source_group("Source/VulcantG/Wrapper" FILES ${VulcantG_Wrapper_Files})

set(VulcantG_WrapperResource_Files
    "VulcantG/Wrapper/Resource/VulcanBuffer.h"
    "VulcantG/Wrapper/Resource/VulcanBuffer.cpp"
    "VulcantG/Wrapper/Resource/VulcanImage.h"
    "VulcantG/Wrapper/Resource/VulcanImage.cpp"
    "VulcantG/Wrapper/Resource/VulcanSet.h"
    "VulcantG/Wrapper/Resource/VulcanSet.cpp"
    "VulcantG/Wrapper/Resource/VulcanResource.h"
)
source_group("Source/VulcantG/Wrapper/Resource" FILES ${VulcantG_WrapperResource_Files})

set(VulcantG_WrapperGraphic_Files
    "VulcantG/Wrapper/Graphic/VulcanGraphicCommand.cpp"
    "VulcantG/Wrapper/Graphic/VulcanGraphicCommand.h"
    "VulcantG/Wrapper/Graphic/VulcanGraphicPipeline.h"
    "VulcantG/Wrapper/Graphic/VulcanGraphicPipeline.cpp"
)
source_group("Source/VulcantG/Wrapper/Graphic" FILES ${VulcantG_WrapperGraphic_Files})

set(VulcantG_Files
    "VulcantG/VulcantG/VulcantGDevice.h"
    "VulcantG/VulcantG/VulcantGDevice.cpp"
    "VulcantG/VulcantG/VulcantGShader.h"
    "VulcantG/VulcantG/VulcantGShader.cpp"
    "VulcantG/VulcantG/VulcantGComputeCommand.h"
    "VulcantG/VulcantG/VulcantGComputeCommand.cpp"
    "VulcantG/VulcantG/VulcantGWindow.h"
    "VulcantG/VulcantG/VulcantGWindow.cpp"
    "VulcantG/VulcantG/VulcantGInput.h"
    "VulcantG/VulcantG/VulcantGInput.cpp"
    "VulcantG/VulcantG/VulcantGUi.h"
    "VulcantG/VulcantG/VulcantGUi.cpp"
)
source_group("Source/VulcantG/VulcantG" FILES ${VulcantG_Files})

set(VulcantG_Resource_Files
    "VulcantG/VulcantG/Resource/VulcantGBuffer.h"
    "VulcantG/VulcantG/Resource/VulcantGBuffer.cpp"
    "VulcantG/VulcantG/Resource/VulcantGImage.h"
    "VulcantG/VulcantG/Resource/VulcantGImage.cpp"
    "VulcantG/VulcantG/Resource/VulcantGSet.h"
    "VulcantG/VulcantG/Resource/VulcantGSet.cpp"
    "VulcantG/VulcantG/Resource/VulcantGResource.h"
)
source_group("Source/VulcantG/VulcantG/Resource" FILES ${VulcantG_Resource_Files})

set(VulcantG_Graphic_Files
    "VulcantG/VulcantG/Graphic/VulcantGGraphicCommand.h"
    "VulcantG/VulcantG/Graphic/VulcantGGraphicCommand.cpp"
    "VulcantG/VulcantG/Graphic/VulcantGGraphicPipeline.h"
    "VulcantG/VulcantG/Graphic/VulcantGGraphicPipeline.cpp"
)
source_group("Source/VulcantG/VulcantG/Graphic" FILES ${VulcantG_Graphic_Files})

set(Source_Files
    "register_types.h"
    "register_types.cpp"
    "ExampleRunner.h"
    "ExampleRunner.cpp"    
)
source_group("Source" FILES ${Source_Files})

set(ALL_FILES
    ${Source_Files}
    ${VulcantG_Wrapper_Files}
    ${VulcantG_WrapperResource_Files}
    ${VulcantG_WrapperGraphic_Files}
    ${VulcantG_Files}
    ${VulcantG_Resource_Files}
    ${VulcantG_Graphic_Files}
)

add_library(VulcantG SHARED ${ALL_FILES})
set_property(TARGET VulcantG PROPERTY DBG_POSTFIX d)
set_property(TARGET VulcantG PROPERTY CXX_STANDARD 23)


target_include_directories(VulcantG PRIVATE 
"${CMAKE_CURRENT_SOURCE_DIR}/src"
./../Vulcant/Source
./
)

target_link_libraries(VulcantG PUBLIC 
godot::cpp 
Vulcant
Examples
)

add_custom_command(TARGET VulcantG POST_BUILD 
               COMMAND ${CMAKE_COMMAND} -E copy_directory 
               $<TARGET_FILE_DIR:VulcantG>              
                ${CMAKE_SOURCE_DIR}/godotProject/bin)