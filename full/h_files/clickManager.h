#ifndef CLICK_MANAGER_H
#define CLICK_MANAGER_H

extern Menu myMenu;
extern ActionFn actionHandlers[]; 

enum ButtonType {
  BTN_BACK,
  BTN_PUSH,
  BTN_CONFIRM
};

class ClickManager {
private:
    ContextType currentContext = CTX_DEFAULT;
    unsigned long debounce = 150;
    unsigned long lastClick = 0;

public:
    void setContext(ContextType ctx) { currentContext = ctx; }
    ContextType getContext() const { return currentContext; }

    // Fonction principale appelée dans loop()
    void handle() {
        if (millis() - lastClick < debounce) return;

        bool backPressed    = !digitalRead(PIN_BACK);
        bool pushPressed    = !digitalRead(PIN_PUSH);
        bool confirmPressed = !digitalRead(PIN_CON);

        if (backPressed || pushPressed || confirmPressed) {
            screenManager.refreshActivity();
        }

        if      (backPressed)    { lastClick = millis(); dispatch(BTN_BACK); }
        else if (pushPressed)    { lastClick = millis(); dispatch(BTN_PUSH); }
        else if (confirmPressed) { lastClick = millis(); dispatch(BTN_CONFIRM); }
    }

private:

    // ==============================
    //  DISPATCH selon CONTEXTE
    // ==============================
    void dispatch(ButtonType btn) {
        switch (currentContext) {
            case CTX_DEFAULT: handleDefault(btn); break;
            case CTX_MENU:    handleMenu(btn);    break;
            case CTX_EDIT:    handleEdit(btn);    break;
            default: break;
        }
    }

    // ==============================
    //  HANDLERS PAR CONTEXTE
    // ==============================

    // 📌 Contexte DEFAULT : actions selon la CONFIG
    void handleDefault(ButtonType btn) {
        BtnAction action = NONE;
        if (btn == BTN_BACK)    action = configManager.get().back.btnAction;
        if (btn == BTN_PUSH)    action = configManager.get().push.btnAction;
        if (btn == BTN_CONFIRM) action = configManager.get().confirm.btnAction;

        // Si c'est MENU, on ouvre le menu (méthode dédiée)
        if (action == MENU) {
            openMenu();
            return;
        }

        // Sécurité : vérifier bornes avant d'exécuter
        size_t handlersCount = sizeof(actionHandlers) / sizeof(ActionFn);
        if ((size_t)action < handlersCount && actionHandlers[(size_t)action] != nullptr) {
            actionHandlers[(size_t)action]();
        }
    }

    // 📌 Contexte MENU
    void handleMenu(ButtonType btn) {
        if (btn == BTN_BACK) {
            // quitter le menu
            // myMenu.handle() utilise show/loop ; ici on signale la fermeture
            // selon ton implémentation tu peux modifier un flag, ou simplement ressortir du menu
            // Exemple simple :simulate back by setting context back and not doing anything else
            setContext(CTX_DEFAULT);
            return;
        }

        if (btn == BTN_PUSH || btn == BTN_CONFIRM) {
            // exécute l'action de l'item courant (Menu::runAction utilise items[index].action())
            myMenu.runAction();
        }
    }

    // 📌 Contexte EDIT (exemple)
    void handleEdit(ButtonType btn) {
        if (btn == BTN_BACK) {};
        if (btn == BTN_PUSH) {};
        if (btn == BTN_CONFIRM) {};
    }

    void openMenu() {
        ContextType lastContext = currentContext;
        setContext(CTX_MENU);
        myMenu.open();               // bloque dans la gestion du menu (ton code existant)
        setContext(lastContext);       // au retour, on revient au contexte
    }

    // ==============================
    //  Actionneurs réels (système)
    // ==============================

    void executeBtnAction(BtnAction action) {
        switch (action) {

            case OPEN_CLOSE:
                toggleMachine();
                break;

            case FAVORITE_POSITION:
                moveToFavorite();
                break;

            case MENU:
                setContext(CTX_MENU);
                myMenu.open();
                setContext(CTX_DEFAULT);
                break;

            case NONE:
            default:
                break;
        }
    }

    void closeMenu() {
        // à adapter selon ton code
        myMenu.close();
    }

    void exitEditMode() { /* … */ }
    void applyEditValue() { /* … */ }
    void validateEdit() { /* … */ }

    void toggleMachine() { /* moteur */ }
    void moveToFavorite() { /* tes positions */ }
};

ClickManager clickManager;

#endif
