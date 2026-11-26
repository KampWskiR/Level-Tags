#pragma once

using namespace geode::prelude;

#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include "tagsSelect.hpp"
#include "../tagsManager.hpp"

#include "credits.hpp"
#include "uiSquare.hpp"
#include "kofiPopup.hpp"
#include <random>

class SearchFilters;

class TagsSearch : public cocos2d::CCLayer {
public:
    async::TaskHolder<geode::utils::web::WebResponse> m_listener;
    CCMenu* includeMenu;
    CCMenu* excludeMenu;
    CCMenuItemSpriteExtra* searchBtn;
    std::vector<std::string> includeTags;
    std::vector<std::string> excludeTags;
    bool includeSelected = true;
    matjson::Value levelPages;
    int fetchCount = 0;
    CCLabelBMFont* sortResultLabel;
    CCLabelBMFont* versionResultLabel;
    SearchFilters* searchFilters;
    int sort = 0;
    int version = 0;

    virtual bool init() override;
    void sortChange(CCObject* sender);
    void versionChange(CCObject* sender);
    void createInclude(CCPoint pos);
    void createExclude(CCPoint pos);
    void createGametype(CCPoint pos);
    void createSort(CCPoint pos);
    void createVersion(CCPoint pos);
    void createDifficulty(CCPoint pos);
    void createRating(CCPoint pos);
    void credits(CCObject*);
    void settings(CCObject*);
    void kofi(CCObject*);
    void onTags(cocos2d::CCObject* sender);
    void updateTags(bool include, std::vector<std::string> tags);
    void search(CCObject*);
    void keyDown(cocos2d::enumKeyCodes key, double timestamp) override;

    void onBack(CCObject*);
    static CCScene* scene();
    static TagsSearch* create();
};