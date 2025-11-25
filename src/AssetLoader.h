//
// Created by mario flores on 11/11/25.
//
#pragma once
#include <map>
#include <vector>
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <SFML/Audio/SoundBuffer.hpp>

namespace Timber
{
    class AssetLoader
    {
    public:
        AssetLoader();
        ~AssetLoader();
        sf::Font* getFont(const std::string &key) const;
        sf::Texture* getTexture(const std::string &key) const;
        sf::SoundBuffer* getSound(const std::string &key) const;
        void loadFonts(const std::vector<std::string> &fontPaths);
        void loadTextures(const std::vector<std::string> &textures);
        void loadSounds(const std::vector<std::string> &sounds);
    private:
        std::map<std::string, sf::Font>* m_fonts = nullptr;
        std::map<std::string, sf::Texture>* m_textures = nullptr;
        std::map<std::string, sf::SoundBuffer>* m_sounds = nullptr;
        const std::string PATH = std::filesystem::current_path().parent_path() / "assets";
    };
}