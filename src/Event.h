#pragma once
#include <functional>
#include <queue>
#include <vector>

struct GameEvent {
    int tick = 0;
    std::function<void()> action;
};

struct EventCompare {
    bool operator()(const GameEvent& a, const GameEvent& b) const {
        return a.tick > b.tick; // min-heap (earliest tick first)
    }
};

class EventQueue {
public:
    void schedule(int tick, std::function<void()> action) {
        queue.push({tick, std::move(action)});
    }

    void processUpTo(int currentTick) {
        while (!queue.empty() && queue.top().tick <= currentTick) {
            auto ev = queue.top();
            queue.pop();
            if (ev.action) ev.action();
        }
    }

    bool empty() const { return queue.empty(); }

private:
    std::priority_queue<GameEvent, std::vector<GameEvent>, EventCompare> queue;
};