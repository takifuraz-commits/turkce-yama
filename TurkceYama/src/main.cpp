#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <matjson.hpp>
#include <unordered_map>
#include <string>

using namespace geode::prelude;

static std::unordered_map<std::string, std::string> g_translations;
static bool g_loaded = false;

void loadTranslations() {
    if (g_loaded) return;
    g_loaded = true;

    auto path = Mod::get()->getResourcesDir() / "tr.json";
    auto res = file::readJson(path);
    if (!res) {
        log::error("tr.json okunamadi: {}", res.unwrapErr());
        return;
    }

    auto json = res.unwrap();
    if (!json.isObject()) return;

    for (auto const& [key, val] : json) {
        if (val.isString()) {
            g_translations[key] = val.asString().unwrapOr("");
        }
    }
}

std::string translateText(const char* original) {
    if (!original) return "";
    if (!g_loaded) loadTranslations();

    std::string str(original);
    auto it = g_translations.find(str);
    if (it != g_translations.end()) {
        return it->second;
    }
    return str;
}

class $modify(TRLabelBMFont, cocos2d::CCLabelBMFont) {
    static cocos2d::CCLabelBMFont* create(const char* str, const char* fntFile, float width, cocos2d::CCTextAlignment alignment, cocos2d::CCPoint imageOffset) {
        std::string translated = translateText(str);
        return CCLabelBMFont::create(translated.c_str(), fntFile, width, alignment, imageOffset);
    }

    void setString(const char* newString, bool needUpdateLabel) {
        std::string translated = translateText(newString);
        CCLabelBMFont::setString(translated.c_str(), needUpdateLabel);
    }
};