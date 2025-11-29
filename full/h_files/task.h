#ifndef TASK_H
#define TASK_H

struct Task {
    bool active = false;
    unsigned long start = 0;
    int state = 0;
};
Task backgroundTask;

void actionLongue() {
    backgroundTask.active = true;
    backgroundTask.start = millis();
    backgroundTask.state = 0;
}

void runBackgroundTask() {
    if (!backgroundTask.active) return;

    unsigned long now = millis();

    switch (backgroundTask.state) {

        case 0:
            // étape 1
            // ex: allumer un message
            u8g2.clearBuffer();
            u8g2.setCursor(10, 20);
            u8g2.print("Etape 1...");
            u8g2.sendBuffer();

            backgroundTask.state = 1;
            backgroundTask.start = now;
            break;

        case 1:
            if (now - backgroundTask.start > 1000) {
                // étape 2
                u8g2.clearBuffer();
                u8g2.setCursor(10, 20);
                u8g2.print("Etape 2...");
                u8g2.sendBuffer();

                backgroundTask.state = 2;
                backgroundTask.start = now;
            }
            break;

        case 2:
            if (now - backgroundTask.start > 1000) {
                // FIN
                backgroundTask.active = false;
            }
            break;
    }
}

#endif