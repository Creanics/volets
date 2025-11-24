#include <EEPROM.h>
#define MAX_ARRAY_SIZE 10

#define MAGIC_ADDRESS 0
#define CONFIG_ADDRESS 2
#define MAGIC_NUMBER 0x42AA

enum ValueType : uint8_t {
  TYPE_INT,
  TYPE_FLOAT,
  TYPE_INT_ARRAY,
  TYPE_FLOAT_ARRAY,
  TYPE_BTNACTION
};

enum BtnAction : uint8_t {
  NONE = 0,
  OPEN_CLOSE = 1,
  FAVORITE_POSITION = 2,
  MENU = 3
};

struct ConfigValue {
  ValueType type;
  uint8_t length;

  union {
    int value;
    float floatValue;
    int values[MAX_ARRAY_SIZE];
    float floatValues[MAX_ARRAY_SIZE];
    BtnAction btnAction;
  };
};

struct Config {
  ConfigValue back;
  ConfigValue push;
  ConfigValue confirm;
  ConfigValue favorite_position;
  ConfigValue screenTime;
  ConfigValue menuTime;
  ConfigValue degreeTime;
};

Config factoryConfig = {
  { TYPE_BTNACTION, 1, { .btnAction = OPEN_CLOSE } }, // back
  { TYPE_BTNACTION, 1, { .btnAction = MENU } },       // push
  { TYPE_BTNACTION, 1, { .btnAction = FAVORITE_POSITION } },  // confirm
  { TYPE_INT_ARRAY, 2, { .values = { 15, 15 } } },    // favorite_position
  { TYPE_INT,       1, { .value = 30000 } },          // screenTime
  { TYPE_INT,       1, { .value = 10000 } },          // menuTime
  { TYPE_INT_ARRAY, 2, { .values = { 1, 2000 } } }    // degreeTime
};



class ConfigManager {
  private:
    Config userConfig;

    void save(const Config& cfg) {
      EEPROM.put(CONFIG_ADDRESS, cfg);
    }

    void load(Config& cfg) {
      EEPROM.get(CONFIG_ADDRESS, cfg);
    }

  public:
    ConfigManager() {}

    // Chargement + magic number
    void init() {
      uint16_t magic;
      EEPROM.get(MAGIC_ADDRESS, magic);

      if (magic != MAGIC_NUMBER) {
        // EEPROM vierge → config d'usine
        save(factoryConfig);
        EEPROM.put(MAGIC_ADDRESS, MAGIC_NUMBER);
      }

      load(userConfig);
    }

    // Réinitialiser la config
    void reset() {
      save(factoryConfig);
      EEPROM.put(MAGIC_ADDRESS, MAGIC_NUMBER);
      load(userConfig);
    }

    // Forcer sauvegarde de la config modifiée
    void saveUserConfig() {
      save(userConfig);
    }

    // Accès en lecture/écriture
    Config& get() {
      return userConfig;
    }

    const Config& factory() const {
      return factoryConfig;
    }

    // Utilitaires (optionnel)
    void printDebug() {
      #ifdef DEBUG
      Serial.println("=== CONFIG ===");
      Serial.print("Back: "); Serial.println(userConfig.back.btnAction);
      Serial.print("Push: "); Serial.println(userConfig.push.btnAction);
      Serial.print("Confirm: "); Serial.println(userConfig.confirm.btnAction);
      Serial.print("Preferred: "); Serial.print(userConfig.favorite_position.values[0]);
      Serial.print(", "); Serial.println(userConfig.favorite_position.values[1]);
      Serial.print("ScreenTime: "); Serial.println(userConfig.screenTime.value);
      Serial.print("MenuTime: "); Serial.println(userConfig.menuTime.value);
      Serial.print("DegreeTime: "); 
      Serial.print(userConfig.degreeTime.values[0]);
      Serial.print(", "); Serial.println(userConfig.degreeTime.values[1]);
      #endif
    }
};

ConfigManager configManager;

void configReset() {
  configManager.printDebug();
  configManager.reset();
  configManager.printDebug();
}