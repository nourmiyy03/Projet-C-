#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

// ensemble de constantes nommees
enum class LightState {
    LIGHT_GREEN,
    LIGHT_YELLOW,
    LIGHT_RED
};

class TrafficLight {
private:
    LightState state;
    float timer; //temps écoulé dans l'état actuel
    float greenDuration;
    float yellowDuration;
    float redDuration;
    bool priorityMode;
    float priorityDuration;
    float priorityTimer; //compteur
    float offset;  //décalage temporel pour synchronisation

public:
    TrafficLight(float off = 0.0f);
    void update(float deltaTime);//Elle gère l'évolution dans le temps
    LightState getState() const;
    void setPriority(bool p); // pour activer/désactiver le mode prioritaire
    void forceGreen() { state = LightState::LIGHT_GREEN; timer = 0; }
    void forceRed() { state = LightState::LIGHT_RED; timer = 0; }  //Méthodes inline pour forcer des états spécifiques
    bool getPriorityMode() const { return priorityMode; }
};

#endif