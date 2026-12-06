#pragma once  // 防止重复包含

//#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>//字体
#include <SFML/Window/VideoMode.hpp>
//#include <SFML/Graphics.hpp>


#include "include/view/screen.h"
#include "logic/contract/renderData.h"
#include "render/assetCache.h"


class Renderer{
private:
    //渲染
    //RenderData renderData_;//删掉，传参限制生命周期
    

    void renderSetView(sf::RenderWindow& window, const Screen& screen);

    void renderItem(sf::RenderWindow& window, const RenderData& renderData);
    void renderDebugPanel(sf::RenderWindow& window, const RenderData& renderData);

    void drawAsset(sf::RenderTarget& target, const AssetSpec& spec, const sf::Texture* tex, const Rect& area, const Vec2 offset = Vec2{});
    void drawAsset(sf::RenderTarget& target, const AssetSpec& spec, const sf::Texture* tex, const Box& box, const Vec2 offset = Vec2{});

    void onEnter();
    void onExit();

    AssetCache assets_;      // ← 新增

    // 临时调试用
    sf::Font   debugFont_;          
    bool       debugFontOk_ = false;

public:
    Renderer() { onEnter(); }//构造函数，创建窗口

    //渲染
    void render(sf::RenderWindow& window, const Screen& screen, const RenderData& renderData);
    
};