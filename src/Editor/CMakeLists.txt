# CMakeLists.txt - Editor module build script

cmake_minimum_required(VERSION 3.10)
project(Editor)

# Add source files
add_executable(Editor
    Editor.cpp
    Editor.h
    EditorContext.h
    EditorContext.cpp
    EditorDefine.h
    EditorScene.h
    EditorScene.cpp

    DebugRenderer.h
    DebugRenderer.cpp

    "AssetManagement/EditorAssetRegistryEntry.h"
    "AssetManagement/EditorAssetRegistry.h"
    "AssetManagement/EditorAssetRegistry.cpp"
    "AssetManagement/Definitions/TextureDefinition.h"
    "AssetManagement/Definitions/MeshDefinition.h"
    "AssetManagement/Definitions/ModelDefinition.h"
    "AssetManagement/Definitions/ModelMetadata.h"
    "AssetManagement/ProjectAssetScanner.h"
    "AssetManagement/ProjectAssetScanner.cpp"

    Controllers/CameraEditorController.h
    Controllers/CameraEditorController.cpp
    Controllers/EntityController.h
    Controllers/EntityController.cpp
    Controllers/SceneController.h
    Controllers/SceneController.cpp
    Controllers/ResourceController.h
    Controllers/ResourceController.cpp
    Controllers/ScriptController.h
    Controllers/ScriptController.cpp
    Controllers/ProjectController.h
    Controllers/ProjectController.cpp
    Controllers/DotNetCliController.h
    Controllers/DotNetCliController.cpp

    Helpers/FileHelper.h
    Helpers/FileHelper.cpp
    Helpers/ImGuiHelper.h
    Helpers/ImGuiHelper.cpp
    Helpers/TextureHelper.h
    Helpers/TextureHelper.cpp

    Importers/BaseModelImporter.h
    Importers/AssimpModelImporter.h
    Importers/AssimpModelImporter.cpp
    Importers/TextureImporter.h
    Importers/TextureImporter.cpp

    Loggers/EditorLogSink.h
    Loggers/EditorLogSink.cpp

    Models/EditorConfiguration.h
    Models/EditorConfiguration.cpp
    Models/ProjectConfiguration.h
    Models/Result.h
    Models/Model.h
    Models/FileIcon.h
    Models/FileDialogConfig.h
    "Models/GameExportConfiguration.h"
    
    "Packaging/PackagedAsset.h"
    "Packaging/DefaultAssetCollector.h"
    "Packaging/DefaultAssetCollector.cpp"
    "Packaging/ProjectAssetExtractor.h"
    "Packaging/ProjectAssetExtractor.cpp"
    "Packaging/AssetDependencyValidator.h"
    "Packaging/AssetDependencyValidator.cpp"
    "Packaging/ProjectPackagingResult.h"
    "Packaging/ProjectPackager.h" 
    "Packaging/ProjectPackager.cpp"

    Serializers/ProjectConfigurationSerializer.h
    Serializers/ProjectConfigurationSerializer.cpp
    Serializers/ModelSerializer.h
    Serializers/ModelSerializer.cpp

    "Shipment/GameplayCompilationResult.h" 
    "Shipment/GameplayCompiler.h" 
    "Shipment/GameplayCompiler.cpp" 
    "Shipment/GameExportResult.h" 
    "Shipment/GameExporter.h" 
    "Shipment/GameExporter.cpp"

    UI/Modals/BaseModal.h
    UI/Modals/BaseModal.cpp
    UI/Modals/ImportResourceModal.h
    UI/Modals/ImportResourceModal.cpp
    UI/Modals/GetNameModal.h
    UI/Modals/GetNameModal.cpp
    UI/Modals/OpenProjectModal.h
    UI/Modals/OpenProjectModal.cpp
    UI/Modals/FileDialogModal.h
    UI/Modals/FileDialogModal.cpp
    "UI/Modals/GameExportModal.h" 
    "UI/Modals/GameExportModal.cpp"

    UI/Views/ColorView.h
    UI/Views/ColorView.cpp
    UI/Views/LogView.h
    UI/Views/LogView.cpp
    UI/Views/MaterialView.h
    UI/Views/MaterialView.cpp

    UI/Windows/BaseWindow.h
    UI/Windows/BaseWindow.cpp
    UI/Windows/GameWindow.h
    UI/Windows/GameWindow.cpp
    UI/Windows/HierarchyWindow.h
    UI/Windows/HierarchyWindow.cpp
    UI/Windows/LoggerWindow.h
    UI/Windows/LoggerWindow.cpp
    UI/Windows/PropertyWindow.h
    UI/Windows/PropertyWindow.cpp
    UI/Windows/SceneWindow.h
    UI/Windows/SceneWindow.cpp
    UI/Windows/ProjectWindow.h
    UI/Windows/ProjectWindow.cpp
    UI/Windows/FileExplorerWindow.h
    UI/Windows/FileExplorerWindow.cpp
    UI/Windows/ResourceManagerWindow.h
    UI/Windows/ResourceManagerWindow.cpp
    UI/Windows/MaterialWindow.h
    UI/Windows/MaterialWindow.cpp
    UI/Windows/TextEditorWindow.h
    UI/Windows/TextEditorWindow.cpp

    Vendors/imgui/imconfig.h
    Vendors/imgui/imgui.cpp
    Vendors/imgui/imgui.h
    Vendors/imgui/imgui_demo.cpp
    Vendors/imgui/imgui_draw.cpp
    Vendors/imgui/imgui_internal.h
    Vendors/imgui/imgui_tables.cpp
    Vendors/imgui/imgui_widgets.cpp
    Vendors/imgui/imstb_rectpack.h
    Vendors/imgui/imstb_textedit.h
    Vendors/imgui/imstb_truetype.h
    Vendors/imgui/GraphEditor.cpp
    Vendors/imgui/GraphEditor.h
    Vendors/imgui/ImCurveEdit.cpp
    Vendors/imgui/ImCurveEdit.h
    Vendors/imgui/ImGradient.cpp
    Vendors/imgui/ImGradient.h
    Vendors/imgui/ImGuizmo.cpp
    Vendors/imgui/ImGuizmo.h
    Vendors/imgui/ImSequencer.cpp
    Vendors/imgui/ImSequencer.h
    Vendors/imgui/ImZoomSlider.h
    Vendors/imgui/imgui_impl_opengl3.cpp
    Vendors/imgui/imgui_impl_opengl3.h
    Vendors/imgui/imgui_impl_opengl3_loader.h
    Vendors/imgui/imgui_impl_glfw.cpp
    Vendors/imgui/imgui_impl_glfw.h
    Vendors/ImGuiColorTextEdit/TextEditor.cpp  
     )

# Link dependencies
add_dependencies(Editor 
    CSharpCore
    PrepareDotNetRuntime)
target_link_libraries(Editor PRIVATE
    Profiling
    Core
    glm::glm
    glfw
    glad
    assimp
    nlohmann_json
)

target_compile_definitions(Editor PRIVATE
    DREAMENGINE_BUILD_CONFIGURATION="$<CONFIG>"
)

# Include directories
#target_include_directories(Editor PRIVATE
#    ${CMAKE_SOURCE_DIR}/src/Core
#    ${CMAKE_SOURCE_DIR}/src/Vendors/glfw/include
#    ${ASSIMP_DIR}
#    ${JSON_DIR}
#)

# Copy Assets folder
add_custom_command(TARGET Editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/src/Editor/Assets
        $<TARGET_FILE_DIR:Editor>/Assets
)

# Copy imgui.default.ini to root
set(DEFAULT_IMGUI_INI "${CMAKE_SOURCE_DIR}/src/editor/assets/imgui.default.ini")

add_custom_command(TARGET Editor POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:Editor>"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${DEFAULT_IMGUI_INI}" "$<TARGET_FILE_DIR:Editor>/imgui.ini"
  VERBATIM)

# Copy Core.dll after build (needed at runtime)
add_custom_command(TARGET Editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Core>
        $<TARGET_FILE_DIR:Editor>
)

# C++20 support
set_target_properties(Editor PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)
