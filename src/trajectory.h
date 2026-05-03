#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include <vector>
#include <glm/glm.hpp>

class Trajectory {
public:
    std::vector<glm::vec3> points;
    int currentIndex = 0;
    float speed = 1.0f;

    glm::vec3 currentPosition = glm::vec3(0.0f);

    void addPoint(glm::vec3 p) {
        points.push_back(p);
        if (points.size() == 1)
            currentPosition = p;
    }

    void update(float deltaTime) {
        if (points.size() < 2) return;

        glm::vec3 target = points[currentIndex];
        glm::vec3 direction = target - currentPosition;

        float distance = glm::length(direction);

        if (distance < 0.05f) {
            currentIndex = (currentIndex + 1) % points.size();
        } else {
            direction = glm::normalize(direction);
            currentPosition += direction * speed * deltaTime;
        }
    }
};

#endif