#include "common.h"

#include <stdint.h>
#include <string.h>

#define ASSET_TABLE_CAPACITY 512
#define FONT_CACHE_CAPACITY 16
#define DEFAULT_FONT_PATH "./external/font/ZCOOLKuaiLe-Regular.ttf"
#define FALLBACK_FONT_PATH "./external/font/ALGER.TTF"

typedef struct
{
    char* path;
    SDL_Surface* surface;
    SDL_Texture* texture;
} ImageAssetEntry;

typedef struct
{
    int pt_size;
    TTF_Font* font;
} FontCacheEntry;

static ImageAssetEntry g_image_table[ASSET_TABLE_CAPACITY];
static int g_surface_index_table[ASSET_TABLE_CAPACITY];
static FontCacheEntry g_font_cache[FONT_CACHE_CAPACITY];
static bool g_ttf_initialized = false;

static unsigned int HashString(const char* str)
{
    unsigned int hash = 2166136261u;
    while (*str)
    {
        hash ^= (unsigned char)(*str++);
        hash *= 16777619u;
    }
    return hash;
}

static unsigned int HashPointer(const void* ptr)
{
    uintptr_t value = (uintptr_t)ptr;
    value ^= value >> 16;
    value *= 0x45d9f3bu;
    value ^= value >> 16;
    return (unsigned int)value;
}

static void RegisterSurfaceIndex(SDL_Surface* surface, int entry_index)
{
    if (surface == NULL)
    {
        return;
    }
    unsigned int slot = HashPointer(surface) % ASSET_TABLE_CAPACITY;
    for (int i = 0; i < ASSET_TABLE_CAPACITY; i++)
    {
        int idx = (int)((slot + (unsigned int)i) % ASSET_TABLE_CAPACITY);
        if (g_surface_index_table[idx] == -1 || g_image_table[g_surface_index_table[idx]].surface == surface)
        {
            g_surface_index_table[idx] = entry_index;
            return;
        }
    }
}

static int FindEntryBySurface(SDL_Surface* surface)
{
    if (surface == NULL)
    {
        return -1;
    }
    unsigned int slot = HashPointer(surface) % ASSET_TABLE_CAPACITY;
    for (int i = 0; i < ASSET_TABLE_CAPACITY; i++)
    {
        int idx = (int)((slot + (unsigned int)i) % ASSET_TABLE_CAPACITY);
        int entry_index = g_surface_index_table[idx];
        if (entry_index == -1)
        {
            return -1;
        }
        if (g_image_table[entry_index].surface == surface)
        {
            return entry_index;
        }
    }
    return -1;
}

void AssetsInit(void)
{
    memset(g_image_table, 0, sizeof(g_image_table));
    for (int i = 0; i < ASSET_TABLE_CAPACITY; i++)
    {
        g_surface_index_table[i] = -1;
    }
    memset(g_font_cache, 0, sizeof(g_font_cache));

    if (!g_ttf_initialized)
    {
        if (TTF_Init() == 0)
        {
            g_ttf_initialized = true;
        }
    }
}

void AssetsQuit(void)
{
    for (int i = 0; i < ASSET_TABLE_CAPACITY; i++)
    {
        if (g_image_table[i].texture != NULL)
        {
            SDL_DestroyTexture(g_image_table[i].texture);
            g_image_table[i].texture = NULL;
        }
        if (g_image_table[i].surface != NULL)
        {
            SDL_FreeSurface(g_image_table[i].surface);
            g_image_table[i].surface = NULL;
        }
        if (g_image_table[i].path != NULL)
        {
            free(g_image_table[i].path);
            g_image_table[i].path = NULL;
        }
        g_surface_index_table[i] = -1;
    }

    for (int i = 0; i < FONT_CACHE_CAPACITY; i++)
    {
        if (g_font_cache[i].font != NULL)
        {
            TTF_CloseFont(g_font_cache[i].font);
            g_font_cache[i].font = NULL;
            g_font_cache[i].pt_size = 0;
        }
    }

    if (g_ttf_initialized)
    {
        TTF_Quit();
        g_ttf_initialized = false;
    }
}

static int FindOrInsertPathEntry(const char* path)
{
    if (path == NULL || path[0] == '\0')
    {
        return -1;
    }

    unsigned int slot = HashString(path) % ASSET_TABLE_CAPACITY;
    for (int i = 0; i < ASSET_TABLE_CAPACITY; i++)
    {
        int idx = (int)((slot + (unsigned int)i) % ASSET_TABLE_CAPACITY);
        if (g_image_table[idx].path == NULL)
        {
            SDL_Surface* loaded = IMG_Load(path);
            if (loaded == NULL)
            {
                return -1;
            }
            size_t len = strlen(path) + 1;
            g_image_table[idx].path = (char*)malloc(len);
            if (g_image_table[idx].path == NULL)
            {
                SDL_FreeSurface(loaded);
                return -1;
            }
            memcpy(g_image_table[idx].path, path, len);
            g_image_table[idx].surface = loaded;
            g_image_table[idx].texture = NULL;
            RegisterSurfaceIndex(loaded, idx);
            return idx;
        }
        if (strcmp(g_image_table[idx].path, path) == 0)
        {
            return idx;
        }
    }
    return -1;
}

SDL_Surface* AssetLoadSurface(const char* path)
{
    int idx = FindOrInsertPathEntry(path);
    if (idx < 0)
    {
        return NULL;
    }
    return g_image_table[idx].surface;
}

SDL_Texture* AssetGetTexture(SDL_Surface* surface)
{
    if (surface == NULL || renderer == NULL)
    {
        return NULL;
    }

    int idx = FindEntryBySurface(surface);
    if (idx >= 0)
    {
        if (g_image_table[idx].texture == NULL)
        {
            g_image_table[idx].texture = SDL_CreateTextureFromSurface(renderer, surface);
        }
        return g_image_table[idx].texture;
    }
    return NULL;
}

SDL_Texture* AssetLoadTexture(const char* path)
{
    int idx = FindOrInsertPathEntry(path);
    if (idx < 0 || renderer == NULL)
    {
        return NULL;
    }
    if (g_image_table[idx].texture == NULL && g_image_table[idx].surface != NULL)
    {
        g_image_table[idx].texture = SDL_CreateTextureFromSurface(renderer, g_image_table[idx].surface);
    }
    return g_image_table[idx].texture;
}

TTF_Font* AssetGetFont(int pt_size)
{
    if (pt_size <= 0)
    {
        pt_size = 24;
    }
    if (!g_ttf_initialized)
    {
        if (TTF_Init() != 0)
        {
            return NULL;
        }
        g_ttf_initialized = true;
    }

    for (int i = 0; i < FONT_CACHE_CAPACITY; i++)
    {
        if (g_font_cache[i].font != NULL && g_font_cache[i].pt_size == pt_size)
        {
            return g_font_cache[i].font;
        }
    }

    TTF_Font* font = TTF_OpenFont(DEFAULT_FONT_PATH, pt_size);
    if (font == NULL)
    {
        font = TTF_OpenFont(FALLBACK_FONT_PATH, pt_size);
    }
    if (font == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < FONT_CACHE_CAPACITY; i++)
    {
        if (g_font_cache[i].font == NULL)
        {
            g_font_cache[i].pt_size = pt_size;
            g_font_cache[i].font = font;
            return font;
        }
    }
    return font;
}

SDL_Surface* AssetRenderOutlinedText(const char* text, int pt_size, SDL_Color color, SDL_Color outline_color, int outline_px)
{
    if (text == NULL || text[0] == '\0')
    {
        return NULL;
    }
    TTF_Font* font = AssetGetFont(pt_size);
    if (font == NULL)
    {
        return NULL;
    }

    if (outline_px <= 0)
    {
        TTF_SetFontOutline(font, 0);
        return TTF_RenderUTF8_Blended(font, text, color);
    }

    TTF_SetFontOutline(font, outline_px);
    SDL_Surface* bg_surf = TTF_RenderUTF8_Blended(font, text, outline_color);
    TTF_SetFontOutline(font, 0);
    if (bg_surf == NULL)
    {
        return NULL;
    }

    SDL_Surface* fg_surf = TTF_RenderUTF8_Blended(font, text, color);
    if (fg_surf == NULL)
    {
        return bg_surf;
    }

    SDL_Rect dst = {outline_px, outline_px, fg_surf->w, fg_surf->h};
    SDL_SetSurfaceBlendMode(fg_surf, SDL_BLENDMODE_BLEND);
    SDL_BlitSurface(fg_surf, NULL, bg_surf, &dst);
    SDL_FreeSurface(fg_surf);
    return bg_surf;
}

void AssetDrawText(const char* text, int pt_size, SDL_Color color, SDL_Rect dst)
{
    if (text == NULL || text[0] == '\0' || renderer == NULL)
    {
        return;
    }
    int outline_px = (pt_size >= 44) ? 3 : ((pt_size >= 22) ? 2 : 1);
    SDL_Color ink = {30, 21, 19, 255};
    SDL_Surface* surf = AssetRenderOutlinedText(text, pt_size, color, ink, outline_px);
    if (surf == NULL)
    {
        return;
    }
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    if (tex != NULL)
    {
        SDL_RenderCopy(renderer, tex, NULL, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}

void AssetDrawTextAligned(const char* text, int pt_size, SDL_Color color, int x, int y, int max_w, int h, int align)
{
    if (text == NULL || text[0] == '\0' || renderer == NULL)
    {
        return;
    }
    int outline_px = (pt_size >= 44) ? 3 : ((pt_size >= 22) ? 2 : 1);
    SDL_Color ink = {30, 21, 19, 255};
    SDL_Surface* surf = AssetRenderOutlinedText(text, pt_size, color, ink, outline_px);
    if (surf == NULL)
    {
        return;
    }

    int draw_h = h > 0 ? h : surf->h;
    int draw_w = (surf->h > 0) ? (surf->w * draw_h / surf->h) : surf->w;
    if (max_w > 0 && draw_w > max_w)
    {
        draw_w = max_w;
    }

    int draw_x = x;
    if (align == 1 && max_w > 0)
    {
        draw_x = x + (max_w - draw_w) / 2;
    }
    else if (align == 2 && max_w > 0)
    {
        draw_x = x + (max_w - draw_w);
    }

    SDL_Rect dst = {draw_x, y, draw_w, draw_h};
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    if (tex != NULL)
    {
        SDL_RenderCopy(renderer, tex, NULL, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}
