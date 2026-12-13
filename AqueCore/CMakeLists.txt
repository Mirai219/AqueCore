add_library(AqueCore STATIC
    src/AqueCore/Application.cpp
    src/AqueCore/ImGuiLayer.cpp
    src/AqueCore/Layer.cpp
    src/AqueCore/LayerStack.cpp
    src/AqueCore/Log.cpp

    src/AqueCore/Asset/AssetManager.cpp
    src/AqueCore/Renderer/Font.cpp
    src/AqueCore/Renderer/TextLayout.cpp
    src/AqueCore/Utils/UTF8.cpp
    src/AqueCore/Scene/Scene.cpp
    src/AqueCore/Scene/SceneRenderer.cpp
    src/AqueCore/Scene/SceneSerializer.cpp

    src/AqueCore/ImGui/imgui_impl_glfw.cpp
    src/AqueCore/ImGui/imgui_impl_opengl3.cpp

    src/AqueCore/Renderer/Buffer.cpp
    src/AqueCore/Renderer/Renderer.cpp
    src/AqueCore/Renderer/RendererAPI.cpp
    src/AqueCore/Renderer/Shader.cpp
    src/AqueCore/Renderer/VertexArray.cpp
    src/AqueCore/Renderer/OpenGL/OpenGLBuffer.cpp
    src/AqueCore/Renderer/OpenGL/OpenGLRendererAPI.cpp
    src/AqueCore/Renderer/OpenGL/OpenGLShader.cpp
    src/AqueCore/Renderer/OpenGL/OpenGLTexture.cpp
    src/AqueCore/Renderer/OpenGL/OpenGLVertexArray.cpp
    src/AqueCore/Renderer/OrthographicCamera.cpp
    src/AqueCore/Renderer/PerspectiveCamera.cpp
    src/AqueCore/Renderer/Renderer2D.cpp

    src/Platform/GLFW/GLFWInput.cpp
    src/Platform/GLFW/GLFWWindow.cpp
    src/Platform/OpenGL/OpenGLContext.cpp
)

target_include_directories(AqueCore PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/vendor/entt>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/vendor/json>"
)
target_include_directories(AqueCore PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/stb"
)

target_compile_features(AqueCore PUBLIC cxx_std_20)

target_compile_definitions(AqueCore
    PUBLIC
        AQC_PLATFORM_WINDOWS
        GLFW_INCLUDE_NONE
        $<$<CONFIG:Debug>:AQC_ENABLE_ASSERTS>
    PRIVATE
        IMGUI_IMPL_OPENGL_LOADER_CUSTOM
)

# Public because AqueCore headers expose types from these libraries
# (spdlog in Log.h, ImGui via ImGuiLayer, GLFW via the platform layer).
target_link_libraries(AqueCore
    PUBLIC
        glfw::glfw
        glad::glad
        imgui::imgui
        spdlog::spdlog_header_only
        glm::glm
        freetype
        opengl32
)

aqc_set_output_dirs(AqueCore)
set_target_properties(AqueCore PROPERTIES FOLDER "Engine")
