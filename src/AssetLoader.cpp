//
// Created by mario flores on 11/11/25.
//

#include "AssetLoader.h"

#include <iostream>

namespace Timber
{
    AssetLoader::AssetLoader()
    {
        m_fonts = new std::map<std::string, sf::Font>();
        m_textures = new std::map<std::string, sf::Texture>();
        m_sounds = new std::map<std::string, sf::SoundBuffer>();
    }
    AssetLoader::~AssetLoader()
    {
        delete m_fonts;
        delete m_textures;
        delete m_sounds;
    }
    sf::Font* AssetLoader::getFont(const std::string &key) const
    {
        return &m_fonts->at(key);
    }
    sf::Texture* AssetLoader::getTexture(const std::string &key) const
    {
        return &m_textures->at(key);
    }
    sf::SoundBuffer* AssetLoader::getSound(const std::string &key) const
    {
        return &m_sounds->at(key);
    }
    void AssetLoader::loadFonts(const std::vector<std::string> &fontPaths)
    {
        for (const auto &path : fontPaths) {
            const auto [it, success] = m_fonts->insert({path, sf::Font(PATH + "/fonts/" + path)});
            std::cout << "creating font " << path << "success: " << success << std::endl;
        }
    }
    void AssetLoader::loadTextures(const std::vector<std::string> &textures)
    {
        for (const auto &tex : textures) {
            const auto [it, success] = m_textures->insert({tex, sf::Texture(PATH + "/graphics/" + tex)});
            std::cout << "creating texture " << tex << "success: " << success << std::endl;
        }
    }
    void AssetLoader::loadSounds(const std::vector<std::string> &sounds)
    {
        for (const auto &sound : sounds) {
            const auto [it, success] = m_sounds->insert({sound, sf::SoundBuffer(PATH + "/sound/" + sound)});
            std::cout << "creating sound " << sound << "success: " << success << std::endl;
        }
    }


}
