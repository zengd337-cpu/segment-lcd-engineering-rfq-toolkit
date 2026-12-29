# Инженерный набор и драйверы HT1621 (Arduino / STM32 HAL) для заказных сегментных ЖК-дисплеев

> **Languages:** **[English (README.md)](README.md)** | **Русский**

Открытый инженерный справочник и готовые к применению в серийных проектах **драйверы HT1621 (32×4, 1/4 Duty, 1/3 Bias)** для **Arduino** и **STM32 HAL**, подготовленные командой инженеров приложений **[Yuxiang Display (Shenzhen Yu Xiang Photoelectric Technology Co., Ltd.)](https://www.yuxiang-display.ru/)** — профильного завода с сертификацией **IATF 16949:2016** и **ISO 9001:2015** (производственные площадки в Шэньчжэне и провинции Фуцзянь, Китай, с 2015 года), специализирующегося на заказных монохромных сегментных ЖК-дисплеях (TN/HTN/STN/FSTN/VA, −40°C…+85°C), согласованных модулях подсветки для ЖКИ и сборке плат управления PCBA под ключ.

> **Бесплатные онлайн-инструменты для инженеров (без регистрации):**
> - **Калькулятор выводов COM/SEG, Duty/Bias и драйвера**: [Рассчитать конфигурацию ЖКИ онлайн](https://www.yuxiang-display.ru/monochrome-lcd-indicators/#yx-seg-calc-wrap)
> - **Инженерное руководство на русском языке (PDF, 4 стр.)**: [Скачать Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide-RU.pdf](https://www.yuxiang-display.ru/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide-RU.pdf)
> - **Основные разделы**: [Сегментные ЖК-дисплеи на заказ](https://www.yuxiang-display.ru/monochrome-lcd-indicators/) | [LED-подсветка только для ЖКИ](https://www.yuxiang-display.ru/led-backlight/) | [Сегментный ЖКИ на PCBA + прошивка МК](https://www.yuxiang-display.ru/pcba-solution/)

---

## Структура репозитория

```text
segment-lcd-engineering-rfq-toolkit/
├── README.md                                                      # Документация на английском языке
├── README.ru.md                                                   # Документация на русском языке
├── LICENSE                                                        # Лицензия MIT
└── drivers/
    ├── ht1621_arduino/
    │   ├── HT1621_SegmentLCD.h                                    # Автономный драйвер C++ для Arduino (32x4)
    │   └── examples/SmartMeterDemo/SmartMeterDemo.ino             # Пример для счетчика (1/4 Duty, 1/3 Bias)
    └── ht1621_stm32_hal/
        ├── ht1621_hal.h                                           # Заголовочный файл STM32 HAL (F0/F1/F4/L0/L4/G0)
        └── ht1621_hal.c                                           # Реализация драйвера STM32 HAL на C
```

---

## Быстрый старт: 3-проводное подключение HT1621 (Arduino и STM32)

Микросхема **HT1621** управляет до **128 сегментами (32 SEG × 4 COM, 1/4 Duty, 1/3 Bias)** всего по **3 линиям GPIO микроконтроллера** (`CS`, `WR`, `DATA`) и формирует симметричный переменный сигнал без постоянной составляющей (Zero-DC AC), предотвращая электролиз жидкого кристалла.

```text
+-----------------------+                        +----------------------------+
|  Arduino / STM32 MCU  |                        |   HT1621 + Segment LCD     |
|                       |    CS   (Active Low)   |                            |
|     GPIO (e.g. D10)   |----------------------->|  CS                        |
|     GPIO (e.g. D11)   |    WR   (Rising Edge)  |  WR       COM0..COM3 ----> | Заказной ЖКИ
|     GPIO (e.g. D12)   |    DATA (MSB / LSB)    |  DATA     SEG0..SEG31 ---> | TN/HTN/STN/
|     3.3V / 5.0V       |----------------------->|  VDD / VLCD (через делитель)| FSTN/VA
|     GND               |----------------------->|  VSS                       |
+-----------------------+                        +----------------------------+
```

### Важно: порядок битов и выбор Bias
- Команда (`100` + 8 бит + X) и адрес записи (`101` + 6 бит) передаются **MSB-first** (старшим битом вперед).
- Данные сегментов (`D0…D3`) передаются **LSB-first** (младшим битом вперед, где `D0 = COM0`, `D3 = COM3`).
- Для стандартного 4-COM стекла отправляйте команду **`0x29`** (`1/3 Bias, 4 COM`), а не `0x28` (`1/2 Bias`).

### Пример для Arduino (`HT1621_SegmentLCD.h`)
```cpp
#include "HT1621_SegmentLCD.h"

HT1621_SegmentLCD lcd(/*cs=*/10, /*wr=*/11, /*data=*/12);

void setup() {
  lcd.begin();       // Настройка 1/3 Bias, 4 COM (1/4 Duty), внутренний RC 256 кГц
  lcd.testAllOn();   // Оптическая проверка: зажечь все 128 сегментов
  delay(800);
  lcd.clearAll();
}

void loop() {
  lcd.writeRam(0, 0x0F); // Записать 4 бита COM по адресу SEG0 (по вашей таблице разводки)
  delay(1000);
}
```

### Пример для STM32 HAL (`ht1621_hal.h` / `ht1621_hal.c`)
```c
#include "ht1621_hal.h"

HT1621_HandleTypeDef hlcd = {
  .cs_port = GPIOA, .cs_pin = GPIO_PIN_4,
  .wr_port = GPIOA, .wr_pin = GPIO_PIN_5,
  .data_port = GPIOA, .data_pin = GPIO_PIN_7
};

HT1621_Init(&hlcd);          // 1/3 Bias, 4 COM, SYS_EN, LCD_ON
HT1621_FillAll(&hlcd, 0x0F); // Зажечь все сегменты для проверки
HAL_Delay(500);
HT1621_ClearAll(&hlcd);
HT1621_WriteRam(&hlcd, 0, 0x0B); // Управление SEG0 согласно таблице COM/SEG стекла
```

---

## 1. Питание `VLCD` и температурная компенсация для −40°C…+85°C

Рабочее напряжение, прикладываемое к жидкому кристаллу HT1621B, определяется разностью:

```text
V_op = V_DD − V_VLCD
```

- Чтобы получить максимальный контраст `V_op = V_DD`, вывод **`VLCD` нужно соединить с `GND` (0 В)**.
- Температурный дрейф порога `V_th` у ЖКИ составляет около **`−5…−12 мВ/°C`**. В диапазоне **`−40°C…+85°C` (`ΔT = 125°C`)** это требует повышения `V_op` на морозе и снижения на жаре:
  - При `V_DD = 5 В` и рабочем напряжении стекла `3,0…4,5 В` ставьте **NTC-термистор (например, 10 кОм, B = 3950 K) в верхнее плечо** между `V_DD` и `VLCD`, а постоянный резистор — между `VLCD` и `GND`. На морозе сопротивление NTC растет, `V_VLCD` падает, а `V_op = V_DD − V_VLCD` растет.
  - При `V_DD = 3,3 В`, если на −40°C требуется `V_op = 4,0…4,5 В`, подайте на `VLCD` отрицательное смещение `−1,0…−1,5 В` (соблюдая предел даташита HT1621B: **`V_DD − V_VLCD ≤ 5,5 В`**).
- Для контроля отсутствия электролиза проверьте осциллографом дифференциальный сигнал **`MATH = CH1(COM0) − CH2(SEGx)`**: среднее значение **`|DC offset| < 50 мВ`** при частоте кадра 32–64 Гц.

Подробный разбор: [Подключение сегментного ЖКИ HT1621 к STM32: типовые ошибки и код](https://www.yuxiang-display.ru/technology/podklyuchenie-segmentnogo-zhki-ht1621-stm32-tipovye-oshibki.html) и [Морозостойкий сегментный ЖКИ −40°C для счетчиков и КИПиА](https://www.yuxiang-display.ru/technology/morozostoykiy-segmentnyy-zhki-minus-40-dlya-schetchikov-kipia.html).

---

## 2. Таблица выбора COM/SEG, Duty и оптимального Bias

Формула оценки числа выводов: **`Всего выводов = COM + ceil(Сегменты / COM)`**. Проверить свой проект можно в [онлайн-калькуляторе COM/SEG](https://www.yuxiang-display.ru/monochrome-lcd-indicators/#yx-seg-calc-wrap).

| Мультиплекс (Duty) | Выводы `COM` (`N`) | Оптимальный Bias `1 / (√N + 1)` | Макс. сегментов на 10 `SEG` | Типовой драйвер / МК |
| :--- | :---: | :---: | :---: | :--- |
| **Static (1/1)** | 1 COM | 1/1 Bias | 10 сегментов | Прямые GPIO МК / CD4056 |
| **1/2 Duty** | 2 COM | 1/2 Bias | 20 сегментов | МК с LCD-контроллером (STM8L, MSP430) |
| **1/4 Duty (стандарт)** | 4 COM | **1/3 Bias** | 40 сегментов | **HT1621 (32×4)**, PCF8576, STM32L |
| **1/8 Duty** | 8 COM | **1/4 Bias** | 80 сегментов | **HT1622 (32×8)**, HT1623, BU9796 |
| **1/16 Duty** | 16 COM | **1/5 Bias** | 160 сегментов | Промышленные LCD-контроллеры высокой плотности |

---

## 3. Сравнение технологий TN / HTN / STN / FSTN / VA

| Режим ЖКИ | Контрастность | Угол обзора | Широкий диапазон −40°C…+85°C | Где применяется |
| :--- | :--- | :--- | :---: | :--- |
| **TN** | ~5:1–10:1 | Стандартный (6:00 / 12:00) | Поддерживается | Бюджетные весы, таймеры, простые пульты |
| **HTN** | ~10:1–15:1 | ~80°–100° | Широко применяется | Счетчики воды/газа, термостаты, инверторы |
| **STN** | ~15:1–25:1 | >120° | Поддерживается | Электросчетчики, панели HVAC и лифтов |
| **FSTN** | ~20:1–30:1 | >120°–140° | Отлично | Медицинские приборы, уличная аппаратура КИПиА |
| **VA (BTN негативный)** | **>100:1** | **>160°** | Автомобильный класс | ЭЗС, ИБП, автоприборы, премиальная бытовая техника |

Подробное сравнение: [VA vs FSTN vs HTN vs TN: выбор и диагностика сегментных ЖКИ](https://www.yuxiang-display.ru/technology/va-vs-fstn-vs-htn-vs-tn-segment-lcd-and-troubleshooting.html).

---

## 4. Диагностика типовых проблем и инженерные статьи (RU)

- **Скачать 4-страничный справочник (PDF)**: [Руководство по проектированию и заказу сегментных ЖКИ](https://www.yuxiang-display.ru/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide-RU.pdf)
- **Бледный экран, низкий контраст, «тени» сегментов?** → [Диагностика VLCD, угла обзора (6:00/12:00) и контраста](https://www.yuxiang-display.ru/technology/fix-dim-low-contrast-washed-out-segment-lcd-vlcd-viewing-angle.html)
- **HT1621 + STM32: код, распиновка, Bias 1/3 vs 1/2** → [Руководство по подключению HT1621 к STM32](https://www.yuxiang-display.ru/technology/podklyuchenie-segmentnogo-zhki-ht1621-stm32-tipovye-oshibki.html)
- **Эксплуатация в климате РФ/СНГ при −40°C…+85°C** → [Морозостойкий сегментный ЖКИ −40°C для счетчиков и КИПиА](https://www.yuxiang-display.ru/technology/morozostoykiy-segmentnyy-zhki-minus-40-dlya-schetchikov-kipia.html)
- **Замена снятого с производства дисплея без даташита** → [Реверс-инжиниринг и 1:1 аналоги ЖКИ (МЭЛТ, Интеграл и др.)](https://www.yuxiang-display.ru/technology/zamena-zakaznyh-zhki-melt-integral-analog-pod-zakaz.html)
- **Бюджет оснастки (NRE) и подготовка ТЗ** → [Изготовление ЖК-индикаторов в Китае: цена, оснастка, сроки и шаблон ТЗ](https://www.yuxiang-display.ru/technology/izgotovlenie-zhk-indikatorov-na-zakaz-tsena-osnastka-sroki-kitay.html)
- **Стоимость оснастки, MOQ и сроки серийного выпуска** → [Руководство по NRE, MOQ и срокам поставки](https://www.yuxiang-display.ru/technology/custom-segment-lcd-tooling-cost-nre-moq-lead-time.html)

---

## 5. Шаблон ТЗ (RFQ) и заводские ориентиры

```text
1. Габариты стекла и видимая область (мм): [например, 65,0 × 38,0 мм, VA 60,0 × 30,0 мм]
2. Технология и поляризатор: [TN / HTN / STN / FSTN / VA; позитив/негатив; рефлективный/трансфлективный/трансмиссивный]
3. Направление обзора: [6:00 / 12:00 / сверхширокий VA]
4. Напряжение питания и драйвер: [например, 3,3 В, 1/4 Duty, 1/3 Bias, HT1621 или встроенный LCD STM32]
5. Тип подключения: [металлические выводы PIN / токопроводящая резина Zebra / термосварка / FPC]
6. Температурный диапазон: [0…+50°C / −20…+70°C / −40°C…+85°C]
7. Подсветка (только для ЖКИ): [без подсветки / белая / янтарная / синяя / зеленая / многозонная RGB]
8. Нужно ли решение PCBA + прошивка МК: [только стекло ЖКИ / готовая плата с ЖКИ и прошивкой]
9. Количество образцов и прогноз годового объема: [образцы + годовая серия]
```

**Заводские ориентиры Yuxiang Display (РФ, Беларусь, Казахстан, Узбекистан):**
- **Оснастка (фотошаблон NRE)**: от **`$90 USD`** (минимальная стоимость для сегментного стекла ЖКИ)
- **Встречный 2D/3D чертеж**: **`2–3 рабочих дня`**
- **Функциональные образцы**: **`от 7 дней`** после утверждения чертежа
- **MOQ**: зависит от габаритов стекла (выход изделий с листа материнского стекла)
- **Серийное производство**: **`20 дней`**
- **Качество и гарантия**: `IATF 16949:2016`, `ISO 9001:2015`, `ISO 14001:2015`, `ISO 45001`, `RoHS`, `REACH` • 100% выходной электрический и оптический контроль • **36 месяцев заводской гарантии**

---

## Официальные контакты (Yuxiang Display)
- **Компания**: Shenzhen Yu Xiang Photoelectric Technology Co., Ltd. (основана в 2015 г., заводы в Шэньчжэне и провинции Фуцзянь, Китай)
- **Официальный сайт (РФ и СНГ)**: https://www.yuxiang-display.ru/
- **О заводе и сертификатах**: https://www.yuxiang-display.ru/profile/
- **Сегментные ЖКИ и калькулятор COM/SEG**: https://www.yuxiang-display.ru/monochrome-lcd-indicators/
- **Заказная LED-подсветка для ЖКИ**: https://www.yuxiang-display.ru/led-backlight/
- **Решения ЖКИ + PCBA + прошивка МК**: https://www.yuxiang-display.ru/pcba-solution/
- **PDF-справочник (4 стр., RU)**: https://www.yuxiang-display.ru/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide-RU.pdf
- **Сообщества**: [Telegram @yuxiang_display_ru](https://t.me/yuxiang_display_ru) | [VK vk.ru/yuxianglcd](https://vk.ru/yuxianglcd)
- **Запрос чертежа и расчета**: Kevin Mao — `kevinmao@yuxiang-display.com` | **WhatsApp**: `+86 150 1368 2031`
