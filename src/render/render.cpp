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

                sf::RectangleShape shape({ item.box_.width, item.box_.height });
                shape.setPosition({ item.box_.left(), item.box_.top() });        // Box 是中心坐标 → 转左上角
                shape.setFillColor(sf::Color::Transparent);
                shape.setOutlineColor((item.isHeld_) ? sf::Color::Yellow : sf::Color::Red);
                shape.setOutlineThickness((item.box_.width+item.box_.height)*0.01f);
                window.draw(shape);
                

                // //暂时没有渲染实体的配置表
                // sf::Color Geay = { 160, 160, 160 };

                // sf::RectangleShape shape({ item.box_.fitSize(1.0f).width, item.box_.fitSize(1.0f).height });
                // shape.setPosition({ item.box_.leftFor(1.0f), item.box_.topFor(1.0f) });   // 中心 → 左上角
                // sf::RectangleShape shapeBig({ item.box_.fitSize(1.1f).width, item.box_.fitSize(1.1f).height });//硬凑，不用fit.h?
                // shapeBig.setPosition({ item.box_.leftFor(1.1f), item.box_.topFor(1.1f) });   // 中心 → 左上角

                // sf::RectangleShape shapeBack({ item.box_.fitSize(1.0f).width, item.box_.fitSize(1.0f).height });
                // shapeBack.setPosition({ (float)(item.box_.leftFor(1.0f) - 10.f), (float)(item.box_.topFor(1.0f)) + 10.f });   // 中心 → 左上角
                // sf::RectangleShape shapeBigBack({ item.box_.fitSize(1.1f).width, item.box_.fitSize(1.1f).height });//硬凑，不用fit.h?
                // shapeBigBack.setPosition({ (float)(item.box_.leftFor(1.1f) - 10.f), (float)(item.box_.topFor(1.1f)) + 10.f });   // 中心 → 左上角

                // //放大做临时检测长悬停效果
                // sf::RectangleShape shapeMaxBack({ item.box_.fitSize(1.5f).width, item.box_.fitSize(1.5f).height });//硬凑，不用fit.h?
                // shapeMaxBack.setPosition({ (float)(item.box_.leftFor(1.5f) - 5.f), (float)(item.box_.topFor(1.5f)) + 5.f });   // 中心 → 左上角

                // shapeMaxBack.setFillColor(sf::Color::Cyan);
                // shapeBack.setFillColor(Geay);
                // shapeBigBack.setFillColor(Geay);
                // //shapeMax.setFillColor(sf::Color::Cyan);

                // //是否选择
                // if (item.isHeld_) 
                // {
                //     shape.setFillColor(sf::Color::Yellow);//选择
                //     shapeBig.setFillColor(sf::Color::Yellow);//选择
                // }
                // else {
                //     shape.setFillColor(sf::Color::Red);
                //     shapeBig.setFillColor(sf::Color::Red);
                // }

                // //渲染背景
                // if (item.isLongTimeHover_)window.draw(shapeMaxBack);
                // if(item.isHover_)window.draw(shapeBigBack);
                // else window.draw(shapeBack);

                // //渲染实体
                // if(item.isHover_) window.draw(shapeBig);
                // else window.draw(shape);

                // //std::cout << item.enumKind_ << " ";
            }
        }
    }
    //std::cout << std::endl;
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
    window.display();//限制帧率？？
}