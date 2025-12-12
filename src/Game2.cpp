#include "Game2.h"

Game2::Game2() : m_window(nullptr, sdlWindowDeleter),
m_renderer(nullptr, sdlRendererDeleter),
m_font(nullptr, sdlFontDeleter),
m_texture(nullptr, sdlTextureDeleter),
m_surface(nullptr, sdlSurfaceDeleter),
m_chunk(nullptr, sdlChunkDeleter),
m_music(nullptr, sdlMusicDeleter),
m_texture2(nullptr, sdlTextureDeleter)
{
    m_isRunning = true;
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    if (!TTF_Init())
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "TTF_Init Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    if (Mix_Init(MIX_INIT_OGG | MIX_INIT_MP3) != (MIX_INIT_OGG | MIX_INIT_MP3))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Mix_Init Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    if (!Mix_OpenAudio(0, 0))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Mix_OpenAudio Error: %s", SDL_GetError());
        m_isRunning = false;
    }

    Mix_AllocateChannels(32);            // 分配32个音频通道
    Mix_VolumeMusic(MIX_MAX_VOLUME / 2); // 设置音乐音量
    Mix_Volume(-1, MIX_MAX_VOLUME / 2); // 设置音效音量
    Init();
    velocity = { 100,100 };
}

Game2::~Game2()
{
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    SDL_Quit();
}

void Game2::Init()
{
    m_window.reset(SDL_CreateWindow("Game2", width, height, SDL_WINDOW_RESIZABLE));
    if (!m_window)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_renderer.reset(SDL_CreateRenderer(m_window.get(), 0));
    if (!m_renderer)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateRenderer Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_font.reset(TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf", 32));
    if (!m_font)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "TTF_OpenFont Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_texture2.reset(IMG_LoadTexture(m_renderer.get(), "assets/UI/Electric-Icon.png"));
    if (!m_texture2)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "IMG_LoadTexture Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_chunk.reset(Mix_LoadWAV("assets/sound/UI_button08.wav"));
    if (!m_chunk)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Mix_LoadWAV Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    m_music.reset(Mix_LoadMUS("assets/sound/big-thunder.mp3"));
    if (!m_music)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Mix_LoadMUS Error: %s", SDL_GetError());
        m_isRunning = false;
    }
    Mix_PlayMusic(m_music.get(), -1);
}

void Game2::Update()
{
    float deltaTime = 0.0f;
    static auto lastFrame = SDL_GetTicksNS();
    auto frameStart = SDL_GetTicksNS();
    deltaTime = (frameStart - lastFrame) / 1.0e9f;
    lastFrame = frameStart;
    point.x += velocity.x * deltaTime;
    point.y += velocity.y * deltaTime;
    if (point.x < 0 || point.x > width - stc.x)
    {
        velocity.x = -velocity.x;
    }
    if (point.y < 0 || point.y > height - stc.y)
    {
        velocity.y = -velocity.y;
    }
}

void Game2::Render()
{
    static int count = 0;
    count++;
    static Uint8 r = 0, g = 0, b = 0, a = 0;

    if (count % 30 == 0)
    {
        r = static_cast<Uint8>(dis(gen));
        g = static_cast<Uint8>(dis(gen));
        b = static_cast<Uint8>(dis(gen));
        a = static_cast<Uint8>(dis(gen));
        count = 0;
    }
    SDL_SetRenderDrawColor(m_renderer.get(), 255, 255, 255, 255);
    SDL_RenderClear(m_renderer.get());
    SDL_RenderTexture(m_renderer.get(), m_texture2.get(), nullptr, nullptr);
    SDL_Color color = { r,g,b,a };
    RenderFont("Hello World!", point.x, point.y, color);
    SDL_RenderPresent(m_renderer.get());
    SDL_GetWindowSize(m_window.get(), &width, &height);
}

void Game2::Run()
{
    while (m_isRunning)
    {
        auto start = SDL_GetTicksNS();
        HandleEvents();
        Update();
        Render();
        delta = 1000000000 / FPS - SDL_GetTicksNS() + start;
        if (delta > 0)
        {
            SDL_DelayNS(delta);
        }
    }
}

void Game2::HandleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            m_isRunning = false;
        }
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
        {
            m_isRunning = false;
        }
        if (event.button.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            Mix_PlayChannel(-1, m_chunk.get(), 0);
        }
    }
}

void Game2::RenderFont(const std::string& text, float x, float y, const SDL_Color& color)
{
    m_surface.reset(TTF_RenderText_Solid(m_font.get(), text.c_str(), 0, color));
    m_texture.reset(SDL_CreateTextureFromSurface(m_renderer.get(), m_surface.get()));
    stc.x = static_cast<float>(m_texture->w);
    stc.y = static_cast<float>(m_texture->h);
    SDL_FRect dstrect = { x, y, static_cast<float>(m_texture->w), static_cast<float>(m_texture->h) };
    SDL_RenderTexture(m_renderer.get(), m_texture.get(), nullptr, &dstrect);
}
