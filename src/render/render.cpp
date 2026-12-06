#include "render.h"

#include <iostream>
//#include <memory>//为了unique_ptr(图片路径)

#include <SFML/Graphics.hpp>

#include "include/view/fit.h"
#include "include/box.h"
#include "logic/contract/renderDataItem.h"
#include "include/entityKind.h"
#include "include/cardKind.h"
#include "include/playerKind.h"
//#include "include/config/backgroundTable.h"

namespace {
    // 将 uint32_t 转换为 sf::Color
    sf::Color toColor(uint32_t rgb) {
        return sf::Color((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }

    const Box rectToBox (const Rect& rect)
    {
        return Box( { (float)(rect.pos.x + rect.width / 2), (float)(rect.pos.y + rect.height / 2) }, (float)rect.width, (float)rect.height);
    }

    const Rect boxToRect (const Box& box)
    {
        return { { (int)(box.pos.x - box.width / 2), (int)(box.pos.y - box.height / 2) }, (int)box.width, (int)box.height };
    }
}

void Renderer::renderSetView(sf::RenderWindow &window, const Screen &screen)
{
    // ① 按本帧的屏幕事实建相机
    const float W = static_cast<float>(screen.window.x);
    const float H = static_cast<float>(screen.window.y);
    const float k = screen.scale();
    const sf::Vector2f off = screen.offset();

    sf::View view;
    view.setSize(screen.design);                              // 看多大一块画布
    view.setCenter(screen.design * 0.5f);                     // ★ 中心必须是画布中心，漏了会整体偏一半
    view.setViewport(sf::FloatRect({off.x / W, off.y / H},      // 内容左上角（归一化）
                                   {screen.design.x * k / W,   // 内容占宽
                                    screen.design.y * k / H})); // 内容占高
    window.setView(view);                                      // ② 交给窗口，之后所有 draw 都按它算
}

void Renderer::renderItem(sf::RenderWindow& window, const RenderData& renderData)
{
    //渲染背景
    for(const auto& bg : kBackgroundTable[(int)renderData.Background_])
    {
        const AssetSpec& spec = assetOf(bg.handle);
        drawAsset(window, spec, assets_.textureOf(bg.handle), bg.area);
    }


    const size_t depth = renderData.state_.size() < renderData.item_.size()
                       ? renderData.state_.size() : renderData.item_.size();
    for(size_t i = 0; i < depth; ++i)
    {
        for(const auto& item : renderData.item_[i])
        {
            if(item.type_ == ItemType::Button)
            {
                const AssetSpec& spec = assetOf((ButtonHandle)item.enumKind_);
                drawAsset(window, spec, assets_.textureOf((ButtonHandle)item.enumKind_), item.rect_);

                //临时边框
                if(renderData.debugPanel_)
                {
                    sf::RectangleShape shape({ static_cast<float>(item.rect_.width), static_cast<float>(item.rect_.height) });
                    shape.setPosition({ static_cast<float>(item.rect_.left()), static_cast<float>(item.rect_.top()) });        // Box 是中心坐标 → 转左上角
                    shape.setFillColor(sf::Color::Transparent);
                    shape.setOutlineColor(sf::Color::Red);
                    shape.setOutlineThickness((static_cast<float>(item.rect_.width) + static_cast<float>(item.rect_.height))*0.01f);
                    window.draw(shape);
                }
            }
            else if(item.type_ == ItemType::Entity)
            {
                const float extraScale = item.isLongTimeHover_ ? 1.5f : (item.isHover_ ? 1.1f : 1.0f);
                if(item.enumKind_ == (int)EntityKind::Card)
                {
                    const AssetSpec& spec = assetOf((CardKind)item.enumSubKind_);
                    drawAsset(window, spec, assets_.textureOf((CardKind)item.enumSubKind_), item.box_.fitSize(extraScale), item.offset_);
                }
                else if(item.enumKind_ == (int)EntityKind::Player)
                {
                    const AssetSpec& spec = assetOf((PlayerKind)item.enumSubKind_);
                    drawAsset(window, spec, assets_.textureOf((PlayerKind)item.enumSubKind_), item.box_.fitSize(extraScale));
                }

                //临时边框
                if(renderData.debugPanel_)
                {
                    sf::RectangleShape shape({ item.box_.width, item.box_.height });
                    shape.setPosition({ item.box_.left(), item.box_.top() });        // Box 是中心坐标 → 转左上角
                    shape.setFillColor(sf::Color::Transparent);
                    shape.setOutlineColor((item.isHeld_) ? sf::Color::Yellow : sf::Color::Red);
                    shape.setOutlineThickness((item.box_.width+item.box_.height)*0.01f);
                    window.draw(shape);
                }
            }
                
        }
        
        //渲染实体碰撞箱
        for(const auto& item : renderData.item_[i]){
            if(item.type_ == ItemType::Button&& item.isHover_)
            {
                sf::RectangleShape shape({ static_cast<float>(item.rect_.width), static_cast<float>(item.rect_.height) });
                shape.setPosition({ static_cast<float>(item.rect_.left()), static_cast<float>(item.rect_.top()) });        // Box 是中心坐标 → 转左上角
                shape.setFillColor(sf::Color::Transparent);
                shape.setOutlineColor(sf::Color::Red);
                shape.setOutlineThickness((static_cast<float>(item.rect_.width) + static_cast<float>(item.rect_.height))*0.01f);
                window.draw(shape);
            }
            if(item.type_ == ItemType::Entity && item.isHover_){//仅渲染悬停的实体
                sf::RectangleShape shape({ item.box_.width, item.box_.height });
                shape.setPosition({ item.box_.left(), item.box_.top() });        // Box 是中心坐标 → 转左上角
                shape.setFillColor(sf::Color::Transparent);
                shape.setOutlineColor((item.isHeld_) ? sf::Color::Yellow : sf::Color::Red);
                shape.setOutlineThickness((item.box_.width + item.box_.height)*0.01f);
                window.draw(shape);
            }
        }
    }
}

void Renderer::renderDebugPanel(sf::RenderWindow &window, const RenderData &renderData)
{
    if (!renderData.debugPanel_ || !debugFontOk_) return;

    // u8 字面量永远是 UTF-8，不受 -fexec-charset=GBK 影响，所以中文不会乱码
    static const char kLabel[] = u8"鼠标坐标：";
    sf::String line = sf::String::fromUtf8(kLabel, kLabel + sizeof(kLabel) - 1);

    if (renderData.mousePos_) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "(%d, %d)",
                      renderData.mousePos_->x, renderData.mousePos_->y);
        line += buf;
    } else {
        line += "(out)" ;   // 鼠标在设计区外
    }

    sf::Text text(debugFont_);
    text.setCharacterSize(28);
    text.setFillColor(sf::Color::Black);
    text.setString(line);
    text.setPosition({10.f, 10.f});
    window.draw(text);
}

void Renderer::drawAsset(sf::RenderTarget& target, const AssetSpec& spec, const sf::Texture* tex, const Rect& area, const Vec2 offset)
{
    if (!tex) {// 无美术 / 加载失败
        sf::RectangleShape shape({ float(area.width), float(area.height) });
        shape.setPosition({ float(area.pos.x), float(area.pos.y) });
        shape.setFillColor(toColor(spec.rgb));
        target.draw(shape);
        return;
    }
    // 有美术 / 加载成功
    sf::Sprite sprite(*tex);
    const FitResult res = computeFit(sprite.getLocalBounds().size, area, spec.policy, spec.extraScale);
    sprite.setScale(res.scale);
    sprite.setPosition({res.pos.x + offset.x, res.pos.y + offset.y});
    target.draw(sprite);
}

void Renderer::drawAsset(sf::RenderTarget &target, const AssetSpec &spec, const sf::Texture *tex, const Box &box, const Vec2 offset)
{
    if (!tex) {// 无美术 / 加载失败
        sf::RectangleShape shape({ box.width, box.height });
        shape.setPosition({ box.left(), box.top() });
        shape.setFillColor(toColor(spec.rgb));
        target.draw(shape);
        return;
    }
    // 有美术 / 加载成功
    sf::Sprite sprite(*tex);
    const FitResult res = computeFit(sprite.getLocalBounds().size, box, spec.policy, spec.extraScale);
    sprite.setScale(res.scale);
    sprite.setPosition({res.pos.x + offset.x, res.pos.y + offset.y});
    target.draw(sprite);
}

void Renderer::onEnter()
{
    assets_.loadAll();//加载所有资源，仅在构造函数调用一次

    //临时调试：系统字体。找不到就只画框不画字
    static const char* kFonts[] = {
        "C:/Windows/Fonts/msyh.ttc",    // 微软雅黑，带中文
        "C:/Windows/Fonts/simhei.ttf",
        "C:/Windows/Fonts/consola.ttf"  // 只含西文，兜底
    };
    for (const char* p : kFonts) {
        if (debugFont_.openFromFile(p)) { debugFontOk_ = true; break; }
    }
    if (!debugFontOk_) std::cout << "debug font not found: F1 draws boxes only\n";

    std::cout << "SFML 窗口已启动, 按下Eac退出。" << std::endl;
}

void Renderer::onExit()
{
    //std::cout << "执行关闭窗口操作。" << std::endl;
    //window_.close();
    //std::cout << "SFML 窗口已关闭。" << std::endl;
}

void Renderer::render(sf::RenderWindow& window, const Screen& screen, const RenderData& renderData)
{
    const RenderData renderData_ = renderData;//单帧唯一真相

    renderSetView(window, screen);

    window.clear();//清空上一帧
    renderItem(window, renderData_);
    renderDebugPanel(window, renderData_);

    window.display();//限制帧率？？
}