#pragma once
#include "SDL3/SDL.h"
#include "SDL3_image/SDL_image.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "SDL3_mixer/SDL_mixer.h"
#include <memory>
#include <string>
#include <random>


class Game2
{
public:
    Game2();
    ~Game2();
    void Init();                //初始化视频、音频、字体、事件子系统
    void Update();              //更新游戏状态
    void Render();              //渲染游戏画面
    void Run();                 //游戏主循环
    void HandleEvents();        //处理事件
    void RenderFont(const std::string& text, float x, float y, const SDL_Color& color);
private:
    SDL_FPoint point = { 0 };
    SDL_FPoint velocity = { 0 };
    SDL_FPoint stc = { 0 };
    int width = 800;
    int height = 600;
    bool m_isRunning;           //游戏是否运行
    Uint64 delta;              //时间间隔
    std::mt19937 gen = std::mt19937(std::random_device {}());
    std::uniform_int_distribution<int> dis = std::uniform_int_distribution<int>(0, 255);
private:
    const int FPS = 60;      //帧率

private:
    void  (*sdlWindowDeleter)(SDL_Window* window) =
        [](SDL_Window* window) { if (window)SDL_DestroyWindow(window); };

    void  (*sdlRendererDeleter)(SDL_Renderer* renderer) = [](SDL_Renderer* renderer) { if (renderer)SDL_DestroyRenderer(renderer); };

    void  (*sdlTextureDeleter)(SDL_Texture* texture) = [](SDL_Texture* texture) { if (texture)SDL_DestroyTexture(texture); };

    void  (*sdlSurfaceDeleter)(SDL_Surface* surface) = [](SDL_Surface* surface) { if (surface)SDL_DestroySurface(surface); };

    void  (*sdlFontDeleter)(TTF_Font* font) = [](TTF_Font* font) { if (font)TTF_CloseFont(font); };

    void  (*sdlChunkDeleter)(Mix_Chunk* chunk) = [](Mix_Chunk* chunk) { if (chunk)Mix_FreeChunk(chunk); };

    void  (*sdlMusicDeleter)(Mix_Music* music) = [](Mix_Music* music) { if (music)Mix_FreeMusic(music); };
    std::unique_ptr<SDL_Window, decltype(sdlWindowDeleter)> m_window;
    std::unique_ptr<SDL_Renderer, decltype(sdlRendererDeleter)> m_renderer;
    std::unique_ptr<SDL_Texture, decltype(sdlTextureDeleter)> m_texture;
    std::unique_ptr<SDL_Surface, decltype(sdlSurfaceDeleter)> m_surface;
    std::unique_ptr<TTF_Font, decltype(sdlFontDeleter)> m_font;
    std::unique_ptr<Mix_Chunk, decltype(sdlChunkDeleter)> m_chunk;
    std::unique_ptr<Mix_Music, decltype(sdlMusicDeleter)> m_music;
    std::unique_ptr<SDL_Texture, decltype(sdlTextureDeleter)> m_texture2;

};