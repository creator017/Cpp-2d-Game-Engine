#include"Game.h"

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#include<glm/glm.hpp>
#include<iostream>

Game::Game()
{
    //TODO...
    isRunning = false;
    std::cout<<"Game constructed"<<std::endl;
}
Game::~Game()
{
    std::cout<<"Game Destructor called"<<std::endl;
}
void Game::Initialize()
{
    if(SDL_Init(SDL_INIT_EVERYTHING)!=0)
    {
        std::cerr<<"Error Initializing SDL"<<std::endl;
        return ;
    } 
    //TODO.. Create a window 

    //SDL_DisplayMode displayMode;
    //SDL_GetCurrentDisplayMode(0,&displayMode);


    windowWidth= 800; //displayMode.w;
    windowHeight=600; //displayMode.h;
    window=SDL_CreateWindow(
        NULL,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowHeight,
        SDL_WINDOW_BORDERLESS
    );
    if(!window)// validate if window created
    {
        std::cerr<<"Error Creating a Window"<<std::endl;
        return ;
    }
    renderer=SDL_CreateRenderer(window,-1,0);
    if(!renderer)
    {
        std::cerr<<"Error Creating Renderer"<<std::endl;
        return ;
    }
    SDL_SetWindowFullscreen(window,SDL_WINDOW_FULLSCREEN);
    isRunning=true;
}


void Game::ProcessInput()
{
    SDL_Event sdlEvent;  // this is PURE struct
    while(SDL_PollEvent(&sdlEvent))// process all pending events
    {
        switch (sdlEvent.type)
       {
        case SDL_QUIT:
            isRunning=false;
            
            break;
        case SDL_KEYDOWN:
            if(sdlEvent.key.keysym.sym==SDLK_ESCAPE)
            {
                isRunning=false;
            }
            break;
        
        default:
            break;
        }
    }

}
glm::vec2 playerPosition;
glm::vec2 playerVelocity;
void Game::Setup()
{
    playerPosition = glm::vec2{10.0,20.0};
    playerVelocity = glm::vec2{30.0,0};// pixel change per seconds 
    
}
void Game::Update()
{
    //TODO: update game objects ...

    //*we waste time in while loop 
    //* SDL_TICKS_PASSED(A,B) // checks if A passed B 
    //* ex. A=5002 B= 5000+16 
//? while(!SDL_TICKS_PASSED(SDL_GetTicks(),millisecsPreviousFrame+MILLISECONDS_PER_FRAME));

//*used SDL_DELAY instead to reduce cpu usage
    //time to wait calculated by(MsPerFrame-(currenttime-previouostime))
    // 16 - 5002-5000
    int timeToWait = MILLISECONDS_PER_FRAME-(SDL_GetTicks()-millisecsPreviousFrame);
    
    //validate the time to wait
    if(timeToWait>0 && timeToWait <= MILLISECONDS_PER_FRAME)
    {
        SDL_Delay(timeToWait);
    }

//*     DELTA TIME  (ms-ms)/1000.0 -> seconds 
    double deltaTime=(SDL_GetTicks()-millisecsPreviousFrame)/1000.0f;
    //*GET the milliseconds of the current frame
    millisecsPreviousFrame=SDL_GetTicks();

    //Update the player Position in 2d  //multiply this with deltaTime
    playerPosition.x += playerVelocity.x * deltaTime;
    playerPosition.y += playerVelocity.y * deltaTime;
}
void Game::Render()
{
    SDL_SetRenderDrawColor(renderer,21,21,21,255);
    SDL_RenderClear(renderer);

    // draw a Rectangle object //* primitive
    // SDL_SetRenderDrawColor(renderer,255,255,255,255);
    // SDL_Rect player = {10,10,20,20};//(x,y,w,h)
    // SDL_RenderFillRect(renderer,&player);

    //* Draw a PNG texture
    //get a texture pointer to the png image
    SDL_Surface *surface =IMG_Load("./assets/images/tank-panther-right.png");
    SDL_Texture*texture=SDL_CreateTextureFromSurface(renderer,surface);
    SDL_FreeSurface(surface);

    //where to place the image in the renderer
    SDL_Rect destRect ={
        static_cast<int>(playerPosition.x),
        static_cast<int>(playerPosition.y),
        32,
        32};
    //draw the texture to the renderer
    SDL_RenderCopy(renderer,texture,NULL,&destRect);
    SDL_DestroyTexture(texture);
    


    SDL_RenderPresent(renderer);

}
void Game::Run()
{
    Setup();
    while(isRunning){
    ProcessInput();
    Update();
    Render();
    }

}
void Game::Destroy()
{
    if(renderer){
    SDL_DestroyRenderer(renderer);
    renderer=nullptr;
    }
    if(window){
    SDL_DestroyWindow(window);
    window=nullptr;
    }
    SDL_Quit();
}
