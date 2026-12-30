#include "credits.hpp"

bool CreditsPopup::init() {
    if (!Popup::init(340.f, 220.f, "square.png"_spr)) return false;
    setTitle("Credits");
    m_title->setPositionY(204.f);

    m_mainLayer->addChild(TagsManager::sharedState()->addBgAnim(m_size));
    m_mainLayer->addChild(TagsManager::sharedState()->addCorners(m_size, 1.0f));

    auto descMenu = UIsquare::create(true, {305.f, 163.f});
    descMenu->setPosition({m_mainLayer->getContentWidth() / 2, 105});
    m_mainLayer->addChild(descMenu);

    auto loading = LoadingSpinner::create(20.f);
    loading->setPosition({m_mainLayer->getContentWidth() / 2, 105});
    m_mainLayer->addChild(loading);

    auto req = geode::utils::web::WebRequest();

    m_listener.spawn(
        req.get(fmt::format("{}/credits", Mod::get()->getSettingValue<std::string>("serverUrl"))),
        [this, loading](geode::utils::web::WebResponse value) {
            auto jsonStr = value.string().unwrapOr("{}");
            auto json = matjson::parse(jsonStr).unwrapOr("{}");

            if (loading) m_mainLayer->removeChild(loading);

            auto scroll = ScrollLayer::create({305.f, 160.f}, true, true);
            scroll->setPosition({m_mainLayer->getContentWidth() / 2, 105.f});
            scroll->setStealingTouches(true);
            m_mainLayer->addChild(scroll);

            auto staffMenu = CCMenu::create();
            staffMenu->setPosition({scroll->m_contentLayer->getContentWidth() / 2, 5.f});
            staffMenu->setContentWidth(300);
            staffMenu->setAnchorPoint({0.5, 0});
            staffMenu->setLayout(AxisLayout::create()->setGrowCrossAxis(true)->setAutoScale(false)->setGap(5));
            staffMenu->setID("staff-menu");
            scroll->m_contentLayer->addChild(staffMenu);

            for (const auto& [key, value] : json) {
                auto role = value[0].asString().unwrapOr("");
                auto btn = CCMenuItemSpriteExtra::create( tabSprite(key, role), this, menu_selector(CreditsPopup::btn));
                btn->setID(key);
                btn->setTag(value[1].asInt().unwrapOr(0));
                if (value[1].asInt().unwrapOr(0) == 0) btn->setEnabled(false);

                staffMenu->addChild(btn);
            }
        
            auto docs = CCMenuItemSpriteExtra::create( tabSprite("GD Styles List", "Mod Inspiration"), this, menu_selector(CreditsPopup::docs));
            docs->setID("Docs");
            staffMenu->addChild(docs);
        
            staffMenu->updateLayout();
            scroll->m_contentLayer->setContentSize({staffMenu->getContentWidth(),  staffMenu->getContentHeight()+ 10.f});
            scroll->scrollToTop();
        }
    );

    return true;
}

CCNode* CreditsPopup::tabSprite(std::string name, std::string role) {
    auto bg = UIsquare::create(false, {70.f, 25.f});
    bg->setPosition({bg->getContentWidth() / 2, bg->getContentHeight() / 2});

    auto label = CCLabelBMFont::create(name.c_str(), "goldFont.fnt");
    label->setPosition({bg->getContentWidth() / 2, 18});
    label->limitLabelWidth(60, 0.6, 0.2);
    bg->addChild(label);

    ccColor3B color = { 255, 255, 255 };
    if (role == "developer") color = { 255, 150, 230 };
    else if (role == "admin") color = { 255, 50, 50 };
    else if (role == "moderator") color = { 200, 100, 0 };
    else if (role == "helper") color = { 0, 200, 255 };
    else if (role == "supporter") color = { 200, 0, 255 };

    auto roleLabel = CCLabelBMFont::create(role.c_str(), "bigFont.fnt");
    roleLabel->setPosition({bg->getContentWidth() / 2, 8});
    roleLabel->setColor(color);
    roleLabel->limitLabelWidth(60, 0.25, 0.2);
    bg->addChild(roleLabel);

    return bg;
}

void CreditsPopup::btn(CCObject* sender) {
    ProfilePage::create(sender->getTag(), false)->show();
}

void CreditsPopup::docs(CCObject* sender) {
    web::openLinkInBrowser("https://x.com/stylesofgd");
}

CreditsPopup* CreditsPopup::create() {
    auto popup = new CreditsPopup;
    if (popup->init()) {
        popup->autorelease();
        return popup;
    }
    delete popup;
    return nullptr;
}