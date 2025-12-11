#include "TrafficLight.h"

TrafficLight::TrafficLight(float off) {
    state = LightState::LIGHT_GREEN;    // Le feu commence toujours au VERT
    timer = off;         // Le timer démarre avec la valeur offset
    greenDuration = 5.0f;
    yellowDuration = 2.0f;
    redDuration = 5.0f;
    priorityMode = false;
    priorityDuration = 3.0f;
    priorityTimer = 0.0f;   // Compteur de priorité initialisé à 0
    offset = off;   // Sauvegarde du décalage temporel
}

void TrafficLight::update(float deltaTime) {
   // Quand le mode prioritaire est activé, le feu reste VERT et ignore le cycle normal
    if (priorityMode) {
        priorityTimer = priorityDuration;  // Fixe le timer de priorité à 3 secondes
        state = LightState::LIGHT_GREEN;
        timer = 0;
        return;
    }
   //Après la priorité, le feu reste VERT pendant que priorityTimer diminue jusqu'à 0
        priorityTimer -= deltaTime;
    if (priorityTimer > 0.0f) {
        
        state = LightState::LIGHT_GREEN;
        return;
    }

    timer += deltaTime;
    switch (state) {
        case LightState::LIGHT_GREEN:
            if (timer >= greenDuration) {  // Après 5 secondes de VERT
                state = LightState::LIGHT_YELLOW;
                timer = 0;
            }
            break;
        case LightState::LIGHT_YELLOW:
            if (timer >= yellowDuration) {
                state = LightState::LIGHT_RED;
                timer = 0;
            }
            break;
        case LightState::LIGHT_RED:
            if (timer >= redDuration) {
                state = LightState::LIGHT_GREEN;
                timer = 0;
            }
            break;
    }
}

LightState TrafficLight::getState() const {
    return state;
}

void TrafficLight::setPriority(bool p) {
    priorityMode = p;   // Active ou désactive le mode prioritaire
}