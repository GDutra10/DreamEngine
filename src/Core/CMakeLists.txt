# CMakeList.txt : CMake project for Core, include source and define
# project specific logic here.
#

cmake_minimum_required(VERSION 3.10)
project(Core)

# Add source to this project's executable.
add_library (Core SHARED
	"Timer.cpp"
	"Timer.h"
	"Serializers/IJsonSerializable.h"

	"Application.h"
	"Application.cpp"
	"ApplicationOptions.h"
	
	"Color.h"
	"CoreCApi.h"
	"CoreCApi.cpp"
	"CoreExport.h"
	"EngineDefine.h"

	"Audio/AudioBackend.cpp"
	"Audio/AudioBackend.h"
	"Audio/AudioBackendHandle.h"
	"Audio/AudioBus.h"
	"Audio/AudioClip.h"
	"Audio/AudioHandle.h"
	"Audio/AudioPlayOptions.h"
	"Audio/AudioVoice.h"
	"Audio/Backends/MiniaudioAudioVoice.h"
	"Audio/Backends/MiniaudioBackend.h"
	"Audio/Backends/MiniaudioBackend.cpp"

	"Assets/Audio/AudioAssetData.h"
	"Assets/Audio/AudioAssetSerializer.h"
	"Assets/Audio/AudioAssetSerializer.cpp"
	"Assets/Configurations/GameConfigurationAssetSerializer.h"
	"Assets/Configurations/GameConfigurationAssetSerializer.cpp"
	"Assets/UI/UiAssetData.h"
	"Assets/UI/UiAssetSerializer.h"
	"Assets/UI/UiAssetSerializer.cpp"
	"Assets/Shaders/ShaderAssetData.h"
	"Assets/Shaders/ShaderAssetSerializer.h"
	"Assets/Shaders/ShaderAssetSerializer.cpp"
	"Assets/Textures/TextureAssetData.h"
	"Assets/Textures/TextureAssetSerializer.h"
	"Assets/Textures/TextureAssetSerializer.cpp"
	"Assets/Materials/MaterialAssetData.h"
	"Assets/Materials/MaterialAssetSerializer.h"
	"Assets/Materials/MaterialAssetSerializer.cpp"
	"Assets/Meshes/MeshAssetData.h"
	"Assets/Meshes/MeshAssetSerializer.h"
	"Assets/Meshes/MeshAssetSerializer.cpp"
	"Assets/Prefabs/PrefabAssetData.h"
	"Assets/Prefabs/PrefabAssetSerializer.h"
	"Assets/Prefabs/PrefabAssetSerializer.cpp"
	"Assets/Scenes/SceneAssetData.h"
	"Assets/Scenes/SceneAssetSerializer.h"
	"Assets/Scenes/SceneAssetSerializer.cpp"
	"Assets/Fonts/FontAssetData.h"
	"Assets/Fonts/FontAssetSerializer.h"
	"Assets/Fonts/FontAssetSerializer.cpp"
	"AssetManagement/IAssetRegistry.h"
	"AssetManagement/EntityDependencyCollector.h"
	"AssetManagement/EntityDependencyCollector.cpp"
	"AssetManagement/RuntimeAssetRegistry.h"
	"AssetManagement/RuntimeAssetRegistry.cpp"
	"AssetManagement/IAssetLoader.h"
	"AssetManagement/RuntimeAssetLoader.h"
	"AssetManagement/RuntimeAssetLoader.cpp"

	"ECS/Entity.h"
	"ECS/Entity.cpp"
	"ECS/EntityManager.h"
	"ECS/EntityManager.cpp"
	"ECS/EntityMemoryPool.h"
	"ECS/EntityMemoryPool.cpp"
	"ECS/Components/Component.h"
	"ECS/Components/AudioEmitterComponent.h"
	"ECS/Components/AudioListenerComponent.h"
	"ECS/Components/ColliderComponent.h"
	"ECS/Components/TransformComponent.h"
	"ECS/Components/TransformComponent.cpp" 
	"ECS/Components/MeshComponent.h"
	"ECS/Components/DirectionalLightComponent.h"
	"ECS/Components/MaterialComponent.h"
	"ECS/Components/NativeScriptComponent.h"
	"ECS/Components/ScriptComponent.h"
	"ECS/Components/ChildrenComponent.h"
	"ECS/Components/ParentComponent.h"
	"ECS/Components/CameraComponent.h"
	
	"ECS/Components/UiComponent.h"
	
	"GameSystem/Camera.h" 
	"GameSystem/Game.h"
	"GameSystem/Game.cpp"
	"GameSystem/GlobalLight.h"
	"GameSystem/Scene.cpp"
	"GameSystem/Prefab.h"
	"GameSystem/GameConfiguration.h"
	"GameSystem/Definitions/ColorDefinition.h"
    "GameSystem/Definitions/ComponentsDefinition.h"
    "GameSystem/Definitions/DirectionalLightDefinition.h"
    "GameSystem/Definitions/EntityDefinition.h"
    "GameSystem/Definitions/GlobalLightDefinition.h"
	"GameSystem/Definitions/PrefabEntityDefinition.h"
    "GameSystem/Definitions/SceneDefinition.h"
    "GameSystem/Definitions/TransformDefinition.h"
    "GameSystem/Definitions/Vector3Definition.h"
    "GameSystem/Definitions/Components/AudioEmitterComponentDefinition.h"
    "GameSystem/Definitions/Components/AudioListenerComponentDefinition.h"
    "GameSystem/Definitions/Components/CameraComponentDefinition.h"
    "GameSystem/Definitions/Components/ChildrenComponentDefinition.h"
    "GameSystem/Definitions/Components/ColliderComponentDefinition.h"
    "GameSystem/Definitions/Components/MaterialComponentDefinition.h"
    "GameSystem/Definitions/Components/MeshComponentDefinition.h"
    "GameSystem/Definitions/Components/ParentComponentDefinition.h"
    "GameSystem/Definitions/Components/ScriptComponentDefinition.h"
    "GameSystem/Definitions/Components/UiComponentDefinition.h"
	"GameSystem/Definitions/Resources/MaterialDefinition.h"
	"GameSystem/Definitions/Resources/AudioClipDefinition.h"

	"Helpers/DateHelper.h"
	"Helpers/DateHelper.cpp"
	"Helpers/GUIDHelper.h"
	"Helpers/GUIDHelper.cpp"
	"Helpers/LoggerHelper.h"
	"Helpers/LoggerHelper.cpp"

	"IO/File.h"
	"IO/File.cpp"
	"IO/BinaryWriter.h"
	"IO/BinaryWriter.cpp"
	"IO/BinaryReader.h"
	"IO/BinaryReader.cpp"

	"IO/Packaging/AssetType.h"
	"IO/Packaging/AssetPackEntry.h"
	"IO/Packaging/AssetPackHeader.h"
	"IO/Packaging/ResourceKey.h"
	"IO/Packaging/AssetPackWriter.h"
	"IO/Packaging/AssetPackWriter.cpp"
	"IO/Packaging/ResourceKeyHash.h"
	"IO/Packaging/AssetPackReader.h"
	"IO/Packaging/AssetPackReader.cpp"

	"IO/Streams/IBinaryOutput.h"
	"IO/Streams/IBinaryInput.h"
	"IO/Streams/FileBinaryOutput.h"
	"IO/Streams/FileBinaryOutput.cpp"
	"IO/Streams/FileBinaryInput.h"
	"IO/Streams/FileBinaryInput.cpp"
	"IO/Streams/MemoryBinaryOutput.h"
	"IO/Streams/MemoryBinaryOutput.cpp"
	"IO/Streams/MemoryBinaryInput.h"
	"IO/Streams/MemoryBinaryInput.cpp"

	"Inputs/Input.h" 
	"Inputs/Input.cpp" 
	"Inputs/Key.h" 
	"Inputs/ButtonState.h"
	"Inputs/MouseButton.h"

	"Loggers/ConsoleLogSink.h" 
	"Loggers/ConsoleLogSink.cpp"
	"Loggers/Log.h" 
	"Loggers/LogLevel.h" 
	"Loggers/LogSink.h" 
	"Loggers/Logger.h"
	"Loggers/Logger.cpp"
	"Loggers/LoggerExternal.h"
	"Loggers/LoggerExternal.cpp"

	"Math/Math.h"
	"Math/AABB.h"

	"Platform/Platform.h"
	"Platform/Platform.cpp"

	"Physics/CollisionEvent.h"
	"Physics/CollisionEventType.h"
	"Physics/CollisionPair.h"
	"Physics/PhysicsCollider.h"
	"Render/MeshGeometry.h"

	"Render/RenderAPI.cpp" 
	"Render/Vertex.h"
	"Render/Texture.h"
	"Render/Shader.h"
	"Render/Mesh.h"
	"Render/RenderAPI.h"
	"Render/Material.h"
	"Render/RenderType.h" 
	"Render/TextureType.h" 
	"Render/Shape.h"
	"Render/FrameBuffer.h"
	"Render/OutlineOptions.h"
	"Render/OutlineScope.h"
	"Render/OpenGL/OpenGLFrameBuffer.h"
	"Render/OpenGL/OpenGLFrameBuffer.cpp"
	"Render/OpenGL/OpenGLMesh.h" 
	"Render/OpenGL/OpenGLMesh.cpp" 
	"Render/OpenGL/OpenGLShader.h" 
	"Render/OpenGL/OpenGLRenderAPI.h"
	"Render/OpenGL/OpenGLRenderAPI.cpp"
	"Render/Factories/MeshFactory.h" 
	"Render/Factories/MeshFactory.cpp" 
	"Render/Helpers/RenderTypeHelper.h"
	"Render/PrimitiveTopology.h" 
	"Render/RenderView.h" 
	"Render/RenderPipeline.h"
	"Render/RenderPipeline.cpp"
	"Render/RenderViewProvider.h"
	"Render/RenderViewProvider.cpp"
	"Render/RenderPass.h"
	"Render/OpenGL/OpenGLTexture.h"
	"Render/OpenGL/OpenGLTexture.cpp"

	"Resources/Resource.h"
	"Resources/ResourceManager.h"
	"Resources/ResourceManager.cpp"
	"Resources/Font.h"
	"Resources/TextureLoader.h"
	"Resources/TextureLoader.cpp"
	
	"Scripting/coreclrhost.h"
	"Scripting/NativeScript.h"
	"Scripting/NativeScript.cpp"
	"Scripting/ScriptEngine.h"
	"Scripting/ScriptEngine.cpp" 
	"Scripting/Script.h" 
	"Scripting/Script.cpp" 
	"Scripting/ScriptInfo.h"
	"Scripting/ScriptEventHandler.h"
	"Scripting/ScriptEventHandler.cpp"
	"Scripting/ScriptEngineOptions.h"
	"Scripting/ScriptRegistry.h"
	"Scripting/ScriptRegistry.cpp"
	
	"Serializers/AudioClipSerializer.h"
	"Serializers/AudioClipSerializer.cpp"
	"Serializers/EntityDefinitionSerializer.h"
    "Serializers/EntityDefinitionSerializer.cpp"
	"Serializers/MaterialSerializer.h"
    "Serializers/MaterialSerializer.cpp"
    "Serializers/PrefabEntityDefinitionSerializer.h"
    "Serializers/PrefabEntityDefinitionSerializer.cpp"
	"Serializers/SceneDefinitionSerializer.h"
    "Serializers/SceneDefinitionSerializer.cpp"
    "Serializers/ShaderSerializer.h"
    "Serializers/TextureSerializer.h"
    "Serializers/TextureSerializer.cpp"
    "Serializers/UiContentSerializer.h"
    "Serializers/UiContentSerializer.cpp"
	"Serializers/Vec3Serializer.h"
    "Serializers/Vec3Serializer.cpp"

	"Sync/EntitySynchronizer.h" 
	"Sync/EntityData.h" 
	"Sync/EntitySynchronizer.cpp"
	"Sync/InputData.h"
	"Sync/InputSynchronizer.h"
	"Sync/InputSynchronizer.cpp"
	"Sync/GameData.h"
	"Sync/GameSynchronizer.h"
	"Sync/GameSynchronizer.cpp"
	"Sync/SceneData.h"

	"Systems/AudioSystem.h"
	"Systems/AudioSystem.cpp"
	"Systems/InputSystem.h"
	"Systems/InputSystem.cpp"
	"Systems/PhysicsSystem.h"
	"Systems/PhysicsSystem.cpp"

	"UI/UiContent.h"
	"UI/UiManager.h"
	"UI/UiManager.cpp"
	"UI/IUiHandler.h"
	"UI/RmlUI/RmlHandler.h" 
	"UI/RmlUI/RmlHandler.cpp"   
	"UI/RmlUI/CustomRenderInterface_GL3.h" 
	"UI/RmlUI/CustomRenderInterface_GL3.cpp"
	"UI/RmlUI/RmlClickBind.h"
	"UI/RmlUI/RmlUiInstance.h"
	"UI/UiInstance.h"
	"UI/RmlUI/RmlClickListener.h"

	"Vendors/stb_image.h"
	"Vendors/stb_image.cpp"

	"WindowConfiguration.h"
	)

	
set_target_properties(Core PROPERTIES
    #WINDOWS_EXPORT_ALL_SYMBOLS ON
    POSITION_INDEPENDENT_CODE ON
)

# rmlui backend configuration
set(RMLUI_DIR ${CMAKE_SOURCE_DIR}/src/Vendors/RmlUi)
set(RMLUI_BACKENDS_DIR ${RMLUI_DIR}/Backends)

target_sources(Core PRIVATE
  ${RMLUI_BACKENDS_DIR}/RmlUi_Platform_GLFW.cpp
  ${RMLUI_BACKENDS_DIR}/RmlUi_Renderer_GL3.cpp
)

target_include_directories(Core PUBLIC 
	${RMLUI_DIR}/Include
    ${RMLUI_BACKENDS_DIR}
)

target_compile_definitions(Core PRIVATE 
    RMLUI_GL3_CUSTOM_LOADER="glad/glad.h"
)

# add link libraries
target_link_libraries(Core 
	PUBLIC 
		glm::glm
	PRIVATE 
		glfw 
		glad
		RmlUi::Core
		nlohmann_json
		miniaudio)

# Include GLFW headers
#target_include_directories(Core PUBLIC ${CMAKE_SOURCE_DIR}/src/Vendors/glfw/include)
#target_include_directories(Core PUBLIC ${GLM_DIR})
target_include_directories(Core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Define the export macro
target_compile_definitions(Core PRIVATE CORE_EXPORTS)

# Enable Edit and Continue for MSVC in Debug mode
if(MSVC)
    target_compile_options(Core PRIVATE
        $<$<CONFIG:Debug>:/ZI>           # Edit and Continue debug info
        $<$<CONFIG:Debug>:/Od>           # Disable optimizations
        $<$<CONFIG:Debug>:/RTC1>         # Runtime checks
    )
    # Also need to set linker flags for Edit and Continue
    target_link_options(Core PRIVATE
        $<$<CONFIG:Debug>:/INCREMENTAL>  # Incremental linking
        $<$<CONFIG:Debug>:/SAFESEH:NO>   # Disable Safe Exception Handlers (required for /ZI)
    )
endif()

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Core PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
