#include "gui.hpp"
#include <SDL.h>
#include <SDL_opengl.h>
#include <imgui.h>
#include <backends/imgui_impl_sdl2.h>
#include <backends/imgui_impl_opengl3.h>

static SDL_Window* window = nullptr;
static SDL_GLContext gl_context = nullptr;
static bool done = false;

void GUI::init() {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    
    window = SDL_CreateWindow("Trading Simulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 600, 400, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);  // Enable vsync
    
    
    
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    
    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    
}

bool GUI::shouldClose() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL2_ProcessEvent(&event);
        if (event.type == SDL_QUIT)
            done = true;
    }
    return done;
}

void GUI::render(
    const std::vector<std::pair<std::string, std::string>>& outputMetrics,
    const std::vector<std::pair<std::string, std::string>>& inputMetrics
) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Trade Simulation");

    ImGui::Columns(2, nullptr, true);  // Split window into 2 columns

    // Left Panel - Inputs
    ImGui::Text("Input Parameters");
    ImGui::Separator();
    for (const auto& [key, value] : inputMetrics) {
        ImGui::Text("%s: %s", key.c_str(), value.c_str());
    }

    ImGui::NextColumn();  // Move to right panel

    // Right Panel - Outputs
    ImGui::Text("Output Metrics");
    ImGui::Separator();
    for (const auto& [key, value] : outputMetrics) {
        ImGui::Text("%s: %s", key.c_str(), value.c_str());
    }

    ImGui::End();

    ImGui::Render();
    glViewport(0, 0, 600, 400);  // Or dynamically query window size
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    SDL_GL_SwapWindow(window);
}

void GUI::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_GL_DeleteContext(gl_context);  // Add this if gl_context is global or static
    SDL_DestroyWindow(window);
    SDL_Quit();
}
