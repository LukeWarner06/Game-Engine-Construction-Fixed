/*
    GecProject - For GEC students to use as a start point for their projects.
    Already has SFML linked and ImGui set up.
*/

#include "ExternalHeaders.h"
#include "RedirectCout.h"
#include "AnimationClass.h"
#include "TextureManager.h"
#include "GraphicsSystem.h"
#include "MovementClass.h"
#include "EntityClass.h"
#include "WorldSystem.h"

#include <iostream>
#include <SFML/Graphics.hpp>
#include <map>

void DefineGUI();

int main()
{
    // Redirect cout to the Visual Studio output pane
    outbuf ob;
    std::streambuf* sb{ std::cout.rdbuf(&ob) };

    // Redirect cerr
    outbuferr oberr;
    std::streambuf* sberr{ std::cerr.rdbuf(&oberr) };

    // Turn on memory leak checking
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    // Create the SFML window
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "GEC Start Project");
    sf::View cameraView(window.getDefaultView());

    // Sets the dinosaurs origin point to near the centre of its body.
    sf::Vector2f dinosaurOrigin = { 220, 420 };

    // This sets the offset of the collision box to fit around the dinosaurs actual body and not its sprite textures width and height.
    sf::Vector2f dinosaurBodyOffset{ 130, 40 };

    sf::RectangleShape dinosaurCollisionOutline({ 87, 190 });
    sf::Vector2f dinosaurCollision({ 87, 190 });
    dinosaurCollisionOutline.setFillColor(sf::Color::Transparent);
    dinosaurCollisionOutline.setOutlineColor(sf::Color::Yellow);
    dinosaurCollisionOutline.setOutlineThickness({ 1 });

    // Sets the default position of the dinosaur, this anchors the origin.
    sf::Vector2f dinosaurPosition = { 200, 520 };

    // World System creation, adding the 3 test obstacles.
    WorldSystem worldSystem;

    worldSystem.AddObstacle({ 350, 450 }, { 80, 120 });
    worldSystem.AddObstacle({ 550, 400 }, { 120, 40 });
    //worldSystem.AddObstacle({ 700, 300 }, { 60, 100 });

    worldSystem.AddObstacle({ 0, 520 }, { 2400, 80 });

    // Creates the Graphics system, supplying it with the created window,
    GraphicsSystem graphicsSystem(window);

    EntityClass entityClass(dinosaurOrigin, dinosaurPosition, dinosaurBodyOffset, dinosaurCollision);

    // Creates the movement class supplying the entity classes y position.
    MovementClass movementClass(entityClass.GetPosition().y, -600.0f, 2000.0f, 150.0f);

    // Identifies the file paths for the four dinosaur animation sprite sheets.
    std::string dinosaurIdleFileLocation = "Data/Textures/Dinodaur/idle_combined.png";
    std::string dinosaurWalkFileLocation = "Data/Textures/Dinodaur/walk_combined.png";
    std::string dinosaurRunFileLocation = "Data/Textures/Dinodaur/run_combined.png";
    std::string dinosaurJumpFileLocation = "Data/Textures/Dinodaur/jump_combined.png";
    std::string dinosaurDeadFileLocation = "Data/Textures/Dinodaur/dead_combined.png";
    
    // Clock required by ImGui
    sf::Clock uiDeltaClock;

    // Stores the loaded textures for use, by the animation system.
    TextureManager textureManager;

    // Load Textures
    // The application will stop if a required texture cannot be loaded instead of continuing with missing resources.

    if (!textureManager.LoadTexture("dinosaur_idle", dinosaurIdleFileLocation))
    {
        return 1;
    }

    if (!textureManager.LoadTexture("dinosaur_walk", dinosaurWalkFileLocation))
    {
        return 1;
    }

    if (!textureManager.LoadTexture("dinosaur_run", dinosaurRunFileLocation))
    {
        return 1;
    }

    if (!textureManager.LoadTexture("dinosaur_jump", dinosaurJumpFileLocation))
    {
        return 1;
    }

    if (!textureManager.LoadTexture("dinosaur_dead", dinosaurDeadFileLocation))
    {
        return 1;
    }

    //Get Textures
    // The pointers to the stored textures are retrieved without needleslly creating copies.

    sf::Texture* dinosaurIdleTexture = textureManager.GetTexture("dinosaur_idle");

    sf::Texture* dinosaurWalkTexture = textureManager.GetTexture("dinosaur_walk");

    sf::Texture* dinosaurRunTexture = textureManager.GetTexture("dinosaur_run");

    sf::Texture* dinosaurJumpTexture = textureManager.GetTexture("dinosaur_jump");

    sf::Texture* dinosaurDeadTexture = textureManager.GetTexture("dinosaur_dead");

    // Set up ImGui (the UI library) after the textures are loaded and gotten so that if any fail ImGUI is not initalised beforehand.
    if (!ImGui::SFML::Init(window))
        return -1;

    //Animation Classes
    // Each object represents a different dinosaur animation sprite sheet with its own dimensions.

    AnimationClass dinosaurIdle(dinosaurIdleTexture, 682, 474, SpriteLayout::Vertical);
    dinosaurIdle.SetScale(sf::Vector2f(0.5f, 0.5f));
    AnimationClass dinosaurWalk(dinosaurWalkTexture, 682, 474, SpriteLayout::Vertical);
    dinosaurWalk.SetScale(sf::Vector2f(0.5f, 0.5f));
    AnimationClass dinosaurRun(dinosaurRunTexture, 682, 474, SpriteLayout::Vertical);
    dinosaurRun.SetScale(sf::Vector2f(0.5f, 0.5f));
    AnimationClass dinosaurJump(dinosaurJumpTexture, 682, 474, SpriteLayout::Vertical);
    dinosaurJump.SetScale(sf::Vector2f(0.5f, 0.5f));
    AnimationClass dinosaurDead(dinosaurDeadTexture, 682, 474, SpriteLayout::Vertical);
    dinosaurDead.SetScale(sf::Vector2f(0.5f, 0.5f));

    dinosaurIdle.SetOrigin(dinosaurOrigin);
    dinosaurWalk.SetOrigin(dinosaurOrigin);
    dinosaurRun.SetOrigin(dinosaurOrigin);
    dinosaurJump.SetOrigin(dinosaurOrigin);
    dinosaurDead.SetOrigin(dinosaurOrigin);

    //Collection of Animations
    // The map groups animation pointers, by name, which allows the active animation to be selected rather easily.
    std::map<std::string, AnimationClass*> dinosaurAnimationCollection;

    dinosaurAnimationCollection["idle"] = &dinosaurIdle;
    dinosaurAnimationCollection["walk"] = &dinosaurWalk;
    dinosaurAnimationCollection["run"] = &dinosaurRun;
    dinosaurAnimationCollection["jump"] = &dinosaurJump;
    dinosaurAnimationCollection["dead"] = &dinosaurDead;

    // A pointer to identify which animation is currently being updated and rendered on the window.
    AnimationClass* currentAnimation = dinosaurAnimationCollection["idle"];

   const sf::Time movementStep{ sf::seconds(1.0f / 120.f)};
   sf::Time movementTimer{};
   const sf::Time movementLimit{ sf::seconds(0.1f) };

    bool previousSpaceBarState = false;

    float previousFacingState = 1;
  
    while (window.isOpen())
    {
        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Feed ImGui
            ImGui::SFML::ProcessEvent(window, event.value());

            // Pressing these keys switches between idle, walk, run and dead animations.
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Num4)
                {
                    currentAnimation = dinosaurAnimationCollection["jump"];
                    currentAnimation->ResetFrameCount();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num5)
                {
                    currentAnimation = dinosaurAnimationCollection["dead"];
                    currentAnimation->ResetFrameCount();
                }
            }

            // User clicked on window close X
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        // Direction is reset every update.
        sf::Vector2f direction({ 0, 0 });

        // Elapsed time 
        sf::Time dt = uiDeltaClock.restart();
        movementTimer += std::min(dt, movementLimit);

        AnimationClass* desiredAnimation = dinosaurAnimationCollection["idle"];

        // Checks if the player is holding down any movement keys, with independent checks to allow for multiple directions at the same time, i.e. directional movement.
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            direction.x++;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            direction.x--;
        }

        if (direction.length() > 0)
        {
            previousFacingState = direction.x;
        }
        
        bool currentSpaceBarState = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

        if (currentSpaceBarState && !previousSpaceBarState)
        {
            movementClass.RequestJump();
        }

        dinosaurPosition = entityClass.GetPosition();

        if (!movementClass.GetGroundedState())
        {
            desiredAnimation = dinosaurAnimationCollection["jump"];
        }

        previousSpaceBarState = currentSpaceBarState;
        
        // Sets the dinosaurs animation to idle or run based on whether it is moving or not, this has a guard to check for zero direction. It also normalises the speed for diagonal movement to not end up faster than regular 1 directional movement. 
        // Uses time based movement.
        while (movementTimer >= movementStep)
        {
            movementTimer -= movementStep;

            sf::Vector2f previousDinosaurPosition = dinosaurPosition;

            dinosaurPosition = movementClass.MovementUpdate(dinosaurPosition, direction, movementStep);
            dinosaurPosition.x = std::clamp(dinosaurPosition.x, 45.f, 2325.f);

            bool collisionResult = false;

            dinosaurPosition = worldSystem.ResolveCollision(previousDinosaurPosition, dinosaurPosition, entityClass, collisionResult);

            movementClass.MovementStateUpdate(collisionResult);

            entityClass.SetPosition(dinosaurPosition);
        }

        if (movementClass.GetGroundedState() && direction.length() > 0)
        {
            desiredAnimation = dinosaurAnimationCollection["run"];
        }

        if (currentAnimation == dinosaurAnimationCollection["idle"] || currentAnimation == dinosaurAnimationCollection["run"] || currentAnimation == dinosaurAnimationCollection["jump"])
        {
            if (currentAnimation != desiredAnimation)
            {
                currentAnimation = desiredAnimation;
                currentAnimation->ResetFrameCount();
            }
        }

        // The bounds and outline are synced right after movement with colour to show overlap and non-overlap.
        dinosaurCollisionOutline.setPosition(dinosaurPosition + (dinosaurBodyOffset - dinosaurOrigin) * 0.5f);
        if (worldSystem.ObstacleCollision(entityClass))
        {
            dinosaurCollisionOutline.setOutlineColor(sf::Color::Green);
        }

        else
        {
            dinosaurCollisionOutline.setOutlineColor(sf::Color::Red);
        }

        // ImGui must be updated each frame
        ImGui::SFML::Update(window,  dt);

        // The elapsed time from dt is passed to the animation so that its speed is based on time rather than the number of rendered frames.
        currentAnimation->update(dt); 

        // The UI gets defined each time
        DefineGUI();

        
        float cameraCentre = entityClass.GetPosition().x - 200;
        cameraCentre = std::clamp(cameraCentre, 400.f, 2000.f);
        cameraView.setCenter(sf::Vector2f{cameraCentre, 300});

        // Clear the window
        graphicsSystem.BeginFrame();
        window.setView(cameraView);

        // Active sprite receives the shared position.
        currentAnimation->SetPosition(entityClass.GetPosition());
        currentAnimation->SetScale(sf::Vector2f( previousFacingState * 0.5f, 0.5f ));
       
        // Draws the obstacle, the current animation and then the collision outline, in that order to ensure no rendering issues.
        worldSystem.DrawObstacles(graphicsSystem);
        graphicsSystem.DrawAnimation(*currentAnimation);
        graphicsSystem.DrawRectangle(dinosaurCollisionOutline);

        // UI needs drawing last
        window.setView(window.getDefaultView());
        ImGui::SFML::Render(window);

        // Displays the window.
        graphicsSystem.EndFrame();
    }

    std::cout << "Finished!" << std::endl;

    // Shuts down when the main game loop finishes.
	ImGui::SFML::Shutdown();

    return 0;
}

/* 
    Use IMGUI for a simple on screen GUI
    See: https://github.com/ocornut/imgui/wiki/
*/
void DefineGUI()
{
    // Show a simple window that we create ourselves. We use a Begin/End pair to created a named window.
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    ImGui::Begin("GEC");				// Create a window called "3GP" and append into it.

    ImGui::Text("Some Text.");	      	// Display some text (you can use a format strings too)	

    ImGui::Button("Button");			// Buttons return true when clicked (most widgets return true when edited/activated)
    
 //   ImGui::Checkbox("Wireframe", &m_wireframe);	// A checkbox linked to a member variable

  //  ImGui::Checkbox("Cull Face", &m_cullFace);

   // ImGui::SliderFloat("Speed", &gAnimationSpeed, 0.01f, 0.3f);	// Slider from 0.0 to 1.0

    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

    ImGui::End();
}