// подключение библиотеки Arduino Framework
#include <Arduino.h>

// обозначения для управления насосом
#define NASOS_ON HIGH
#define NASOS_OFF LOW

// время последней проверки влажности
unsigned long poslednyayaProverka = 0;
unsigned long nachaloPoliva = 0;
unsigned long maxTimePoliva = 10000;
unsigned long nachaloVpitivaniya = 0;
bool nasosRabotaet = false;
bool ozhidaetVpitivaniya = false;
bool oshibkaPoliva = false;
// функция для настройки датчиков, насоса и подключения к Wi-Fi
void setup() {
    // установка начального времени для отсчёта до первой проверки влажности
    poslednyayaProverka = millis();
    // INPUT принимает сигнал от датчика влажности
    // OUTPUT отправляет сигнал на влключение/отключение насоса
    // настройка GPIO 34 для получения сигнала от датчика влажности
    pinMode(34, INPUT);
    // настройка GPIO 25 для отправки сигнала на насос
    pinMode(25, OUTPUT);
    }

// функция с основной логикой пограммы: проверка влажности, принятие решений о поливе
// и управление насосом
void loop() {
    // вычисление времени, прошедшего с последней проверки влажности
    if (millis() - poslednyayaProverka >= 7200000) {
            // получение значения датчика влажности
            int vlazhnostPochvy = analogRead(34);

            // запись времени последней проверки
            poslednyayaProverka = millis();

            // если значение меньше 1500 и насос выключен, выполняется if
            if (vlazhnostPochvy < 1500 && nasosRabotaet == false) {
                // включение насоса
                digitalWrite(25, NASOS_ON);
                nachaloPoliva = millis();
                nasosRabotaet = true;
            }
    }
        // else не нужен тк есть отдельная проверка времени работы насоса
        // если насос работает дольше установленного времени, выполняется if
        if (nasosRabotaet == true && millis() - nachaloPoliva >= maxTimePoliva) {
            // выключение насоса
            digitalWrite(25, NASOS_OFF);
            // изменение состояния насоса
            nasosRabotaet = false;
            // запись времени выключения насоса для отсчёта
            nachaloVpitivaniya = millis();
            // включение ожидания впитывания воды
            ozhidaetVpitivaniya = true;
        }

        // если ожидание впитывания активно и прошло 10 минут, выполняется if
        if (ozhidaetVpitivaniya == true && millis() - nachaloVpitivaniya >= 600000) {
            // отключение ожидания впитывания
            ozhidaetVpitivaniya = false;
            // повторное получение значения влажности
            int vlazhnostPochvy = analogRead(34);
        }
}