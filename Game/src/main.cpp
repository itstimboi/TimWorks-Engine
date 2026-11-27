
#include <iostream>
#include <string>
#include <chrono>

// Main TimWorks Engine header
#include <TWE/TimWorksEngine.h>

// ============================================================
// GLOBAL ENGINE VARIABLES
// ============================================================

// Graphics renderer configuration
TWE::GraphicsRenderer Renderer;

// Main graphics window
TWE::GraphicsWindow* window = NULL;

// Sound handle for our test sound
TWE::Audio::SoundHandle headcrabSound;

// Tracks whether the sound is currently playing
bool soundPlayed = false;


// ============================================================
// ENGINE INITIALIZATION
// ============================================================

bool InitTWE()
{
    std::cout << "[1/5] Initializing TimWorks Engine..." << std::endl;

    // --------------------------------------------------------
    // Initialize graphics
    // --------------------------------------------------------

    if (!TWE::InitializeGraphics())
    {
        std::cerr << "Failed to initialize graphics!" << std::endl;
        return false;
    }

    std::cout << "Graphics initialized." << std::endl;


    // --------------------------------------------------------
    // Configure graphics renderer
    // --------------------------------------------------------

    Renderer =
    {
        TWE::Renderer::GL,
        TWE::GLRenderer::gl10
    };


    // --------------------------------------------------------
    // Create graphics window
    // --------------------------------------------------------

    std::cout << "[2/5] Creating graphics window..." << std::endl;

    window = TWE::CreateGraphicsWindow(
        800,
        600,
        "Tabuewin",
        Renderer
    );

    if (window == NULL)
    {
        std::cerr << "Failed to create graphics window!" << std::endl;

        TWE::DeInitGraphics();

        return false;
    }

    std::cout << "Graphics window created!" << std::endl;


    // --------------------------------------------------------
    // Initialize input
    // --------------------------------------------------------

    std::cout << "[3/5] Initializing input..." << std::endl;

    TWE::Input::Init(window);

    std::cout << "Input initialized." << std::endl;


    // --------------------------------------------------------
    // Initialize audio
    // --------------------------------------------------------

    std::cout << "[4/5] Initializing audio..." << std::endl;

    TWE::Audio::Init();

    std::cout << "Audio initialized." << std::endl;


    // --------------------------------------------------------
    // Load audio resources
    // --------------------------------------------------------

    std::cout << "[5/5] Loading game resources..." << std::endl;

    headcrabSound = TWE::Audio::Pre_CacheSound(
        "Tests/SFX/headcrab.wav"
    );

    std::cout << "Game resources loaded." << std::endl;

    return true;
}


// ============================================================
// ENGINE SHUTDOWN
// ============================================================

void ShutdownTWE()
{
    std::cout << "Shutting down TimWorks Engine..." << std::endl;

    // --------------------------------------------------------
    // Shut down models
    // --------------------------------------------------------

    TWE::Model::Shutdown();


    // --------------------------------------------------------
    // Shut down audio
    // --------------------------------------------------------

    TWE::Audio::Shutdown();


    // --------------------------------------------------------
    // Shut down input
    // --------------------------------------------------------

    TWE::Input::Shutdown();


    // --------------------------------------------------------
    // Destroy graphics window
    // --------------------------------------------------------

    if (window != NULL)
    {
        TWE::DestroyGraphicsWindow(window);
        window = NULL;
    }


    // --------------------------------------------------------
    // Shut down graphics
    // --------------------------------------------------------

    TWE::DeInitGraphics();

    std::cout << "TimWorks Engine shut down successfully." << std::endl;
}


// ============================================================
// GAME UPDATE
// ============================================================

void UpdateGame()
{
    // Read the current H key state.
    bool hPressed = TWE::Input::IsKeyPressed(
        TWE::Input::Key::H
    );

    // Play the sound once when H is pressed.
    if (hPressed && !soundPlayed)
    {
        std::cout << "[INPUT] H pressed!" << std::endl;

        TWE::Audio::PlaySound(headcrabSound, false);

        soundPlayed = true;
    }

    // Allow another playback after H is released.
    if (!hPressed)
    {
        soundPlayed = false;
    }
}


// ============================================================
// GAME RENDER
// ============================================================

void RenderGame()
{
    // --------------------------------------------------------
    // Draw game objects here
    // --------------------------------------------------------

    // Example:
    //
    // TWE::Model::DrawModel(model, camera.GetTWECamera());

    // Present the rendered frame.
    TWE::GraphicsSwapBuffers(window);
}


// ============================================================
// MAIN GAME LOOP
// ============================================================

void GameLoop()
{
    std::cout << "Entering Tabuewin main loop..." << std::endl;

    while (window != NULL)
    {
        // 1. Process operating system and window events.
        TWE::GraphicsPollEvents();

        // 2. Check whether the window should close.
        if (TWE::GraphicsWindowShouldClose(window))
            break;

        // 3. Update input and game logic.
        UpdateGame();

        // 4. Render the game.
        RenderGame();
    }

    std::cout << "Leaving Tabuewin main loop..." << std::endl;
}


// ============================================================
// PROGRAM ENTRY POINT
// ============================================================

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << "          Starting Tabuewin" << std::endl;
    std::cout << "========================================" << std::endl;

    // Initialize the engine
    if (!InitTWE())
    {
        std::cerr << "Failed to initialize TimWorks Engine!" << std::endl;
        return -1;
    }

    // Run the game
    GameLoop();

    // Clean up engine resources
    ShutdownTWE();

    std::cout << "Tabuewin exited successfully." << std::endl;

    return 0;
}
