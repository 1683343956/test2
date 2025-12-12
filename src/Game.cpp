#include "Game.h"

Game::Game()
{
    Init();
    m_window = createWindow("Game", 800, 600, SDL_WINDOW_RESIZABLE);
    if (!m_window)
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "createWindow", "SDL co");
        m_isRunning = false;
    }
    m_renderer = createRenderer();
    if (!m_renderer)
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "createRenderer", "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    m_texture = createTexture( "assets/UI/Electric-Icon.png");
    if (!m_texture)
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "createTexture", "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    m_font = createFont("assets/font/VonwaonBitmap-16px.ttf", 24);
    if (!m_font)
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "createFont", "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_music = createMusic("assets/sound/silly-ghost-sound-242342.mp3");
    if (!m_music)
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "createMusic", "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    // Mix_VolumeChunk(sound_effect.get(), MIX_MAX_VOLUME * 0.8); // 音效音量80%
    Mix_VolumeMusic(static_cast<int>(MIX_MAX_VOLUME * 0.5));                     // 背景音乐音量50%
    Mix_PlayMusic(m_music.get(), -1); // 循环播放背景音乐
}

Game::~Game()
{

}

void Game::Init()
{
    m_isRunning = true;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS))
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "SDL_Init", "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    if (!TTF_Init())
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "TTF_Init", "TTF could not initialize! TTF_Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    if (Mix_Init(MIX_INIT_OGG | MIX_INIT_MP3) != (MIX_INIT_OGG | MIX_INIT_MP3))
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "Mix_Init", "SDL_mixer could not initialize! SDL_mixer Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    if (!Mix_OpenAudio(0, 0))
    {
        SDL_LogError(SDL_LOG_PRIORITY_ERROR, "Mix_OpenAudio", "SDL_mixer could not initialize! SDL_mixer Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    Mix_AllocateChannels(32);            // 分配16个音频通道
    Mix_VolumeMusic(MIX_MAX_VOLUME / 2); // 设置音乐音量
    Mix_Volume(-1, MIX_MAX_VOLUME / 32); // 设置音效音量
}

void Game::Update()
{
    float deltaTime = 0.0f;
    static auto lastFrame = SDL_GetTicksNS();
    auto currentFrame = SDL_GetTicksNS();
    deltaTime = (currentFrame - lastFrame) / 1000000.0f;
    //数据更新逻辑
    lastFrame = currentFrame;
}

void Game::Render()
{
    //渲染逻辑
    SDL_SetRenderDrawColor(m_renderer.get(), 255, 255, 255, 255);
    SDL_RenderClear(m_renderer.get());
    SDL_RenderTexture(m_renderer.get(), m_texture.get(), nullptr, nullptr);
    RendererFont("Hello SDL2", { 100,200,50,255 }, 10, 10);
    SDL_RenderPresent(m_renderer.get());
}

void Game::Run()
{
    while (m_isRunning)
    {
        auto start = SDL_GetTicksNS();
        HandleEvents();
        Update();
        Render();
        auto end = SDL_GetTicksNS();
        auto time = end - start;
        auto delay = 1000000000 / 60 - time;
        if (delay > 0)
        {
            SDL_DelayNS(delay);
        }
    }
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    SDL_Quit();
}

void Game::HandleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_EVENT_QUIT:
            m_isRunning = false;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_ESCAPE)
                m_isRunning = false;
            break;
        default:
            break;
        }
    }
}