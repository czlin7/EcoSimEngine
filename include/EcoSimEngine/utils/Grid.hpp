#pragma once

#include <SFML/Graphics.hpp>

#include <vector>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <algorithm>
#include <utility>

template <typename T>
class Grid {
	std::size_t m_width{};
	std::size_t m_height{};
	float m_cellSize{ 1.0f }; // world units per cell
	std::vector<T> m_data;

	// private helper to convert (x,y) to index
	inline std::size_t index(int x, int y) const noexcept {
		return static_cast<std::size_t>(y) * m_width + static_cast<std::size_t>(x);
	}
public:
	using Coord = std::pair<int, int>; // (x,y) grid coordinates

public:
	Grid() = default;

	Grid(std::size_t width, std::size_t height, float cellSize = 32.0f, const T& fillvalue = T())
		: m_width(width), m_height(height), m_cellSize(cellSize), m_data(width* height, fillValue) {
		if (width == 0 || height == 0 || cellSize <= 0.0f) {
			throw std::invalid_argument("Grid dimensions and cell size must be positive non-zero values.");
		}
	}

	bool inBounds(int x, int y) const noexcept {
		return x >= 0 && y >= 0 &&
			static_cast<std::size_t>(x) < m_width &&
			static_cast<std::size_t>(y) < m_height;
	}

    T& at(int x, int y) {
        if (!inBounds(x, y)) throw std::out_of_range("Grid::at out of bounds");
        return m_data[index(x, y)];
    }
    const T& at(int x, int y) const {
        if (!inBounds(x, y)) throw std::out_of_range("Grid::at out of bounds");
        return m_data[index(x, y)];
    }

    T& operator()(int x, int y) { return at(x, y); }
    const T& operator()(int x, int y) const { return at(x, y); }

    std::optional<Coord> worldToGrid(float wx, float wy) const noexcept {
        int gx = static_cast<int>(std::floor(wx / m_cellSize));
        int gy = static_cast<int>(std::floor(wy / m_cellSize));
        if (!inBounds(gx, gy)) return std::nullopt;
        return Coord{ gx, gy };
    }

    std::pair<float, float> gridToWorldCenter(int gx, int gy) const noexcept {
        float wx = (static_cast<float>(gx) + 0.5f) * m_cellSize;
        float wy = (static_cast<float>(gy) + 0.5f) * m_cellSize;
        return { wx, wy };
    }

    std::size_t width() const noexcept { return m_width; }
    std::size_t height() const noexcept { return m_height; }
    float cellSize() const noexcept { return m_cellSize; }

    // Debug: draw grid lines
    void draw(sf::RenderTarget& target, const sf::View& view) const {
        sf::FloatRect viewRect(
            view.getCenter().x - view.getSize().x / 2.f,
            view.getCenter().y - view.getSize().y / 2.f,
            view.getSize().x,
            view.getSize().y
        );

        int gx0 = std::max(0, static_cast<int>(std::floor(viewRect.left / m_cellSize)));
        int gy0 = std::max(0, static_cast<int>(std::floor(viewRect.top / m_cellSize)));
        int gx1 = std::min(static_cast<int>(m_width) - 1,
            static_cast<int>(std::floor((viewRect.left + viewRect.width) / m_cellSize)));
        int gy1 = std::min(static_cast<int>(m_height) - 1,
            static_cast<int>(std::floor((viewRect.top + viewRect.height) / m_cellSize)));

        sf::VertexArray lines(sf::Lines);
        for (int gx = gx0; gx <= gx1 + 1; ++gx) {
            float x = gx * m_cellSize;
            lines.append(sf::Vertex(sf::Vector2f(x, gy0 * m_cellSize), sf::Color(150, 150, 150)));
            lines.append(sf::Vertex(sf::Vector2f(x, (gy1 + 1) * m_cellSize), sf::Color(150, 150, 150)));
        }
        for (int gy = gy0; gy <= gy1 + 1; ++gy) {
            float y = gy * m_cellSize;
            lines.append(sf::Vertex(sf::Vector2f(gx0 * m_cellSize, y), sf::Color(150, 150, 150)));
            lines.append(sf::Vertex(sf::Vector2f((gx1 + 1) * m_cellSize, y), sf::Color(150, 150, 150)));
        }
        target.draw(lines);
    }
};
