//
//  main.cpp
//  CellularAutomatonGraphics
//
//  Created by Nyasha Mutazu on 07/08/2025.
//

#include <SDL.h>
#include <iostream>
#include <vector>
#include <random>
#include <chrono>

class Grid {
private:
    int width, height;
    int cell_size;
    std::vector<std::vector<bool>> current;
    std::vector<std::vector<bool>> next;
    
public:
    Grid(int w, int h, int size) : width(w), height(h), cell_size(size) {
        current.resize(height, std::vector<bool>(width, false));
        next.resize(height, std::vector<bool>(width, false));
    }
    
    void set_cell(int x, int y, bool alive) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            current[y][x] = alive;
        }
    }
    
    bool get_cell(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return current[y][x];
        }
        return false;
    }
    
    void toggle_cell(int x, int y) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            current[y][x] = !current[y][x];
        }
    }
    
    int count_neighbours(int x, int y) {
        int count = 0;
        
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;
                if (get_cell(x + dx, y + dy)) {
                    count += 1;
                }
            }
        }
        
        return count;
    }
    
    void update() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int neighbours = count_neighbours(x, y);
                bool alive = current[y][x];
                
                if (alive) {
                    next[y][x] = (neighbours == 2 || neighbours == 3);
                } else {
                    next[y][x] = neighbours == 3;
                }
            }
        }
        
        current.swap(next);
    }
    
    void clear() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                current[y][x] = false;
            }
        }
    }
    
    void randomise(double probability = 0.3) {
        // Use time-based seed instead of random_device
        auto seed = std::chrono::steady_clock::now().time_since_epoch().count();
        std::mt19937 gen(static_cast<std::mt19937::result_type>(seed));
        std::uniform_real_distribution<> dis(0.0, 1.0);
        
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                current[y][x] = dis(gen) < probability;
            }
        }
    }
    
    void add_glider(int start_x, int start_y) {
        std::vector<std::pair<int, int>> pattern = {
            {1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}
        };
        for (auto& cell : pattern) {
            set_cell(start_x + cell.first, start_y + cell.second, true);
        }
    }
    
    void add_blinker(int start_x, int start_y) {
        set_cell(start_x, start_y, true);
        set_cell(start_x + 1, start_y + 1, true);
        set_cell(start_x + 2, start_y + 2, true);
    }
    
    void add_block(int start_x, int start_y) {
        set_cell(start_x, start_y, true);
        set_cell(start_x + 1, start_y, true);
        set_cell(start_x, start_y + 1, true);
        set_cell(start_x + 1, start_y + 1, true);
    }
    
    void render(SDL_Renderer* renderer) {
        // Clear the current background
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);
        
        // Drawing the current grid lines
        SDL_SetRenderDrawColor(renderer, 40, 40, 50, 255);
        for (int x = 0; x <= width; x++){
            SDL_RenderDrawLine(renderer, x * cell_size, 0, x * cell_size, height * cell_size);
        }
        for (int y = 0; y <= height; y++){
            SDL_RenderDrawLine(renderer, y * cell_size, 0, y * cell_size, y * cell_size);
        }
        
        // Draw alive cells
        SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (current[y][x]) {
                    SDL_Rect rect = {
                        x * cell_size + 1,
                        y * cell_size + 1,
                        cell_size - 2,
                        cell_size - 2
                    };
                    SDL_RenderFillRect(renderer, &rect);
                }
            }
        }
        
        SDL_RenderPresent(renderer);
    }
    
    
    std::pair<int, int> screen_to_grid(int screen_x, int screen_y) {
        return {screen_x / cell_size, screen_y / cell_size};
    }
    
    int get_width() const {return width;}
    int get_height() const {return height;}
    int get_cell_size() const {return cell_size;}
};

class Simulation {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    Grid grid;
    bool running;
    bool paused;
    int generation;
    std::chrono::steady_clock::time_point last_update;
    int update_interval; // milliseconds
    
public:
    Simulation(int grid_width, int grid_height, int cell_size) : grid(grid_width, grid_height, cell_size), running(true), paused(true), generation(0), update_interval(200) {
        
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            throw std::runtime_error("SDL could not initialise");
        }
        
        int window_width = grid_width * cell_size;
        int window_height = grid_height * cell_size;
        
        window = SDL_CreateWindow("Conways's Game of Life", SDL_WINDOWPOS_CENTERED,  SDL_WINDOWPOS_CENTERED, window_width, window_height, SDL_WINDOW_SHOWN);
        
        if (!window) {
            SDL_Quit();
            throw std::runtime_error("Window could not be created");
        }
        
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) {
            SDL_DestroyWindow(window);
            SDL_Quit();
            throw std::runtime_error("Renderer could not be created");
        }
        
        last_update = std::chrono::steady_clock::now();
    }
    
    ~Simulation() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    
    void run() {
        // Add some initial patterns/ positions
        grid.add_glider(5, 5);
        grid.add_blinker(15, 10);
        grid.add_block(20, 15);
        
        std::cout << "Conway's Game of Life Controls:" << std::endl;
        std::cout << "SPACE - Play/Pause" << std::endl;
        std::cout << "C - Clear grid" << std::endl;
        std::cout << "R - Randomize grid" << std::endl;
        std::cout << "Mouse - Click to toggle cells" << std::endl;
        std::cout << "ESC - Exit" << std::endl;
        std::cout << "Generation: " << generation << " (PAUSED)" << std::endl;
        
        while (running) {
            handleEvents();
            update();
            render();
        }
    }
    
private:
    void handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                    
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            running = false;
                            break;
                        case SDLK_SPACE:
                            paused = !paused;
                            std::cout << "Generation: " << generation
                                     << (paused ? " (PAUSED)" : " (RUNNING)") << std::endl;
                            break;
                        case SDLK_c:
                            grid.clear();
                            generation = 0;
                            std::cout << "Grid cleared. Generation: 0" << std::endl;
                            break;
                        case SDLK_r:
                            grid.randomise(0.3);
                            generation = 0;
                            std::cout << "Grid randomized. Generation: 0" << std::endl;
                            break;
                    }
                    break;
                    
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        auto [gridX, gridY] = grid.screen_to_grid(event.button.x, event.button.y);
                        grid.toggle_cell(gridX, gridY);
                    }
                    break;
            }
        }
    }
    
    void update() {
        if (!paused) {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update);
            
            if (elapsed.count() >= update_interval) {
                grid.update();
                generation++;
                last_update = now;
                
                // Print generation every 10 steps
                if (generation % 10 == 0) {
                    std::cout << "Generation: " << generation << std::endl;
                }
            }
        }
    }
    
    void render() {
        grid.render(renderer);
    }
};

int main(int argc, char* argv[]) {
    try {
        // Create 80x60 grid with 10px cells = 800x600 window
        Simulation sim(80, 60, 10);
        sim.run();
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}
