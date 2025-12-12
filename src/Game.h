#pragma once
#include "SDL3/SDL.h"
#include "SDL3_image/SDL_image.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "SDL3_mixer/SDL_mixer.h"
#include <memory>
#include <string>

struct SDLWindowDeleter
{
    void operator()(SDL_Window* window) const
    {
        SDL_DestroyWindow(window);
    }
};

struct SDLRendererDeleter
{
    void operator()(SDL_Renderer* renderer) const
    {
        SDL_DestroyRenderer(renderer);
    }
};

struct SDLTextureDeleter
{
    void operator()(SDL_Texture* texture) const
    {
        SDL_DestroyTexture(texture);
    }
};

struct SDLSurfaceDeleter
{
    void operator()(SDL_Surface* surface) const
    {
        SDL_DestroySurface(surface);
    }
};

struct SDLMixerChunkDeleter
{
    void operator()(Mix_Chunk* chunk) const
    {
        Mix_FreeChunk(chunk);
    }
};
struct SDLMusicDeleter
{
    void operator()(Mix_Music* music) const
    {
        Mix_FreeMusic(music);
    }
};
struct SDLFontDeleter
{
    void operator()(TTF_Font* font) const
    {
        TTF_CloseFont(font);
    }
};

using WindowPtr = std::unique_ptr<SDL_Window, SDLWindowDeleter>;
using RendererPtr = std::unique_ptr<SDL_Renderer, SDLRendererDeleter>;
using TexturePtr = std::unique_ptr<SDL_Texture, SDLTextureDeleter>;
using SurfacePtr = std::unique_ptr<SDL_Surface, SDLSurfaceDeleter>;
using MixerChunkPtr = std::unique_ptr<Mix_Chunk, SDLMixerChunkDeleter>;
using MusicPtr = std::unique_ptr<Mix_Music, SDLMusicDeleter>;
using FontPtr = std::unique_ptr<TTF_Font, SDLFontDeleter>;

class Game
{
public:
    Game();
    ~Game();
    void Init();                //初始化视频、音频、字体、事件子系统
    void Update();              //更新游戏状态
    void Render();              //渲染游戏画面
    void Run();                 //游戏主循环
    void HandleEvents();        //处理事件
    // 创建窗口的辅助函数
    inline WindowPtr createWindow(const std::string& title, int w, int h, Uint32 flags)
    {
        return WindowPtr(SDL_CreateWindow(title.c_str(), w, h, flags));
    }
    // 创建渲染器的辅助函数
    inline RendererPtr createRenderer()
    {
        return RendererPtr(SDL_CreateRenderer(m_window.get(), NULL));
    }
    // 创建纹理的辅助函数
    inline TexturePtr createTexture(const std::string& path)
    {
        return TexturePtr(IMG_LoadTexture(m_renderer.get(), path.c_str()));
    }
    // 创建表面转换成纹理辅助函数
    inline TexturePtr createTexture(SurfacePtr& surface)
    {
        return TexturePtr(SDL_CreateTextureFromSurface(m_renderer.get(), surface.get()));
    }
    // 创建表面的辅助函数
    inline SurfacePtr createSurface(const std::string& text, const SDL_Color& textColor)
    {
        return SurfacePtr(TTF_RenderText_Blended(m_font.get(), text.c_str(), 0, textColor));
    }
    // 创建混音器的辅助函数
    inline MixerChunkPtr createMixerChunk(const std::string& path)
    {
        return MixerChunkPtr(Mix_LoadWAV(path.c_str()));
    }
    // 创建音乐的辅助函数
    inline MusicPtr createMusic(const std::string& path)
    {
        return MusicPtr(Mix_LoadMUS(path.c_str()));
    }
    // 创建字体的辅助函数
    inline FontPtr createFont(const std::string& path, float size)
    {
        return FontPtr(TTF_OpenFont(path.c_str(), size));
    }

    void RendererFont(const std::string& text, const SDL_Color& textColor, float x, float y)
    {
        SurfacePtr surface = createSurface(text, textColor);
        TexturePtr texture = createTexture(surface);
        SDL_FRect rect = { x, y, static_cast<float>(surface.get()->w), static_cast<float>(surface.get()->h) };
        SDL_RenderTexture(m_renderer.get(), texture.get(), NULL, &rect);
    }

private:
    WindowPtr m_window;
    RendererPtr m_renderer;
    TexturePtr m_texture;
    SurfacePtr m_surface;
    MixerChunkPtr m_chunk;
    MusicPtr m_music;
    FontPtr m_font;
    bool m_isRunning;
    int FPS;
};