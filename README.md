\# 🚀 STM32 CMSIS GPIO Driver Development



\## 📌 Project Overview



This project demonstrates the complete development flow of a GPIO driver using CMSIS on STM32F401.



The project evolves through three important embedded firmware design stages:



```text

Stage 1 → Register-Level Programming

Stage 2 → Modular Firmware Design

Stage 3 → Driver-Level Architecture

```



The objective is not just LED blinking.



The real goal is understanding how scalable embedded firmware is designed in professional embedded systems.



\---



\# 🎯 Objectives



\- Learn CMSIS register-level programming

\- Understand STM32 peripheral configuration

\- Build reusable firmware modules

\- Design scalable GPIO driver architecture

\- Follow industrial embedded firmware practices



\---



\# 🧠 Development Journey



\# 🟢 Stage 1 — Direct Register Programming



\## 📖 Concept



In Stage 1, GPIO is controlled directly using STM32 registers.



This stage focuses on understanding:



\- RCC clock control

\- GPIO registers

\- Bit manipulation

\- CMSIS register access



\---



\## 💻 Code



```c

\#include "stm32f4xx.h"



void delay(void)

{

&#x20;   for(volatile int i = 0; i < 2000000; i++);

}



int main(void)

{

&#x20;   RCC->AHB1ENR |= (1 << 0);



&#x20;   GPIOA->MODER \&= \~(3 << (5 \* 2));

&#x20;   GPIOA->MODER |=  (1 << (5 \* 2));



&#x20;   while(1)

&#x20;   {

&#x20;       GPIOA->ODR |= (1 << 5);

&#x20;       delay();



&#x20;       GPIOA->ODR \&= \~(1 << 5);

&#x20;       delay();

&#x20;   }

}

```



\---



\## 🧠 What Happens Internally



\### ✔ RCC Clock Enable



```c

RCC->AHB1ENR |= (1 << 0);

```



Enables clock for GPIOA peripheral.



Without enabling the peripheral clock, GPIO registers will not work.



\---



\### ✔ GPIO Mode Configuration



```c

GPIOA->MODER |= (1 << (5 \* 2));

```



Configures PA5 as output mode.



\---



\### ✔ GPIO Output Control



```c

GPIOA->ODR |= (1 << 5);

```



Sets PA5 HIGH.



```c

GPIOA->ODR \&= \~(1 << 5);

```



Sets PA5 LOW.



\---



\## 📤 Output



```text

LED ON → Delay → LED OFF → Delay

```



Continuous blinking on PA5.



\---



\## ❌ Limitation of Stage 1



Problems with this approach:



\- Entire logic inside main.c

\- No abstraction

\- Hardcoded pins

\- Difficult to reuse

\- Not scalable



\---



\# 🟡 Stage 2 — Modular Firmware Development



\## 📖 Why Stage 2 Was Needed



As firmware grows, keeping everything inside main.c becomes difficult.



To solve this:



\- GPIO logic moved into separate driver files

\- Application and driver logic separated

\- Functions introduced for abstraction



This is the first step toward professional firmware architecture.



\---



\## 📁 Structure



```text

Core/Src/

│── main.c



Drivers/

│── gpio.c

│── gpio.h

```



\---



\## 💻 gpio.c



```c

\#include <stm32f4xx.h>



void gpio\_init(void)

{

&#x20;   RCC->AHB1ENR |= (1 << 0);



&#x20;   GPIOA->MODER \&= \~(3 << (5 \* 2));

&#x20;   GPIOA->MODER |=  (1 << (5 \* 2));

}



void led\_on(void)

{

&#x20;   GPIOA->ODR |= (1 << 5);

}



void led\_off(void)

{

&#x20;   GPIOA->ODR \&= \~(1 << 5);

}

```



\---



\## 💻 main.c



```c

\#include "gpio.h"

\#include "SysTick.h"



int main(void)

{

&#x20;   gpio\_init();



&#x20;   while(1)

&#x20;   {

&#x20;       led\_on();

&#x20;       SysTick\_Delayms(1000);



&#x20;       led\_off();

&#x20;       SysTick\_Delayms(1000);

&#x20;   }

}

```



\---



\## 🧠 Improvements Over Stage 1



\### ✔ Hardware abstraction introduced



Application no longer directly accesses registers.



\---



\### ✔ Better code organization



GPIO logic moved into driver file.



\---



\### ✔ Improved readability



main.c now focuses only on application behavior.



\---



\### ✔ Easier debugging and maintenance



Firmware becomes easier to scale.



\---



\## 📤 Output



```text

LED ON (1 second)

LED OFF (1 second)

Repeat continuously

```



\---



\## ❌ Limitation of Stage 2



Still limited because:



\- GPIO pin is fixed

\- No configurable structure

\- Driver not reusable for multiple pins



\---



\# 🔴 Stage 3 — Driver-Level GPIO Architecture



\## 📖 Why Stage 3 Was Needed



Industrial firmware must support:



\- Multiple GPIO pins

\- Different configurations

\- Reusable APIs

\- Scalable architecture



To achieve this, a configurable driver architecture was designed.



\---



\# 📁 Driver Structure



```text

Drivers/GPIO/

├── inc/

│   ├── gpio.h

│   └── gpio\_port.h

│

└── src/

&#x20;   └── gpio.c

```



\---



\# 💻 Application Code



```c

\#include "gpio.h"



int main(void)

{

&#x20;   gpio\_config\_t led1 = {

&#x20;       .pin = 5,

&#x20;       .mode = GPIO\_MODE\_OUTPUT,

&#x20;       .otype = GPIO\_OTYPE\_PP,

&#x20;       .speed = GPIO\_SPEED\_HIGH,

&#x20;       .pupd = GPIO\_NO\_PUPD

&#x20;   };



&#x20;   gpio\_config\_t led2 = {

&#x20;       .pin = 6,

&#x20;       .mode = GPIO\_MODE\_OUTPUT,

&#x20;       .otype = GPIO\_OTYPE\_PP,

&#x20;       .speed = GPIO\_SPEED\_HIGH,

&#x20;       .pupd = GPIO\_NO\_PUPD

&#x20;   };



&#x20;   gpio\_init(GPIOA, \&led1);

&#x20;   gpio\_init(GPIOA, \&led2);



&#x20;   while (1)

&#x20;   {

&#x20;       gpio\_toggle(GPIOA, 5);

&#x20;       gpio\_toggle(GPIOA, 6);



&#x20;       for (volatile int i = 0; i < 2000000; i++);

&#x20;   }

}

```



\---



\# 🧠 Major Improvements



\## ✔ Configuration Structure



```c

gpio\_config\_t

```



Makes the driver configurable and reusable.



\---



\## ✔ Generic Initialization



```c

gpio\_init(GPIOA, \&led1);

```



Single API supports multiple GPIO configurations.



\---



\## ✔ Better Scalability



Driver can now support:



\- Multiple ports

\- Multiple pins

\- Different output modes

\- Pull-up / pull-down

\- Speed configuration



\---



\## ✔ Cleaner Architecture



Application layer separated from hardware layer.



\---



\# 📤 Output



```text

LED1 TOGGLE

LED2 TOGGLE

Repeat continuously

```



\---



\# 📊 Final Comparison



| Stage | Architecture | Scalability | Reusability |

|------|------|------|------|

| Stage 1 | Register-Level | Low | Low |

| Stage 2 | Modular Design | Medium | Medium |

| Stage 3 | Driver Architecture | High | High |



\---



\# 🚀 Key Learning



This project demonstrates the evolution of embedded firmware design:



```text

Direct Register Access

&#x20;       ↓

Modular Firmware

&#x20;       ↓

Scalable Driver Architecture

```



\---



\# 🛠 Technologies Used



\- STM32F401RE

\- CMSIS

\- Embedded C

\- STM32CubeIDE

\- Bare-Metal Programming



\---



\# 📚 Embedded Concepts Covered



\- GPIO Registers

\- RCC Clock Control

\- Bit Manipulation

\- Firmware Layering

\- Driver Development

\- CMSIS Programming

\- Hardware Abstraction

\- Modular Embedded Design



\---



\# ⭐ Conclusion



This project represents how real embedded firmware evolves from simple register access into scalable reusable driver architecture.



The purpose was not simply blinking LEDs.



The actual focus was:



\- firmware architecture

\- scalability

\- abstraction

\- reusable embedded driver development



\---



\# 👨‍💻 Author



Saket Singh



Embedded Systems | Firmware Development | STM32 | CMSIS | Bare-Metal Programming

