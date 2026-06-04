### **ARM Cortex-M: Modes and Privileges**

In ARM Cortex-M architecture, the CPU operates in a specific **Mode** (what it's doing) and a specific **Privilege Level** (what it's allowed to touch). This separation is the foundation of secure and stable RTOS environments.

---

### **1. Thread Mode**

*   **What it is:** The default mode the CPU enters upon reset. It is used to execute "normal" application code or background tasks.
*   **Why it is needed:** To separate the "main" logic of the program from the asynchronous "event" logic (interrupts).
*   **How it works:** Thread mode can be either **Privileged** (full access) or **Unprivileged** (restricted access). This allows an OS to run user tasks in a restricted sandbox.
*   **Embedded C Code:**
    ```c
    int main(void) {
        /* After Reset, the CPU starts here in Thread Mode.
           By default, it is Privileged. */
        while(1) {
            run_application();
        }
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Office Floor.** This is where the regular employees (Tasks) work. They handle the day-to-day business. Some have master keys (Privileged), while most only have access to their own desks (Unprivileged).

---

### **2. Handler Mode**

*   **What it is:** The mode the CPU enters automatically when an exception (Interrupt, SysTick, SVCall, Fault) occurs.
*   **Why it is needed:** To ensure that system-critical events are handled with **absolute authority**. You don't want an interrupt to be "restricted" by user-level security.
*   **How it works:** Handler mode is **ALWAYS Privileged**. It always uses the **Main Stack Pointer (MSP)**. When an ISR finishes, the CPU "returns" to Thread mode.
*   **Embedded C Code:**
    ```c
    void SysTick_Handler(void) {
        /* The hardware automatically switches to Handler Mode here. */
        uint32_t exception_num = __get_IPSR(); 
        if (exception_num != 0) {
            /* IPSR > 0 confirms we are in Handler Mode */
            do_system_tick();
        }
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Emergency Room.** When an ambulance (Interrupt) arrives, the staff (CPU) immediately switches to "Emergency Mode." They have the authority to bypass all regular rules to save the patient.

---

### **3. Privilege Levels (Privileged vs. Unprivileged)**

*   **What it is:** A security attribute in Thread mode. 
    *   **Privileged:** Can access all registers (NVIC, MPU, CONTROL) and all memory.
    *   **Unprivileged:** Cannot access critical system registers and may be restricted from certain memory regions by the MPU.
*   **Why it is needed:** To prevent a buggy "User Task" (like a Bluetooth driver) from accidentally disabling the global interrupt controller (NVIC) and bricking the entire system.
*   **How it works:** Controlled by **Bit 0** of the `CONTROL` register. Once you "drop" to Unprivileged, you **cannot** go back to Privileged mode yourself; you must trigger an exception (like an `SVC` call) to let the Handler mode switch you back.
*   **Embedded C Code:**
    ```c
    void start_user_task(void) {
        /* Drop privilege for the current task */
        __set_CONTROL(__get_CONTROL() | 0x01); /* Set bit 0 to 1 */
        __ISB(); /* Ensure the change takes effect before next line */
        
        /* Now we are in Unprivileged Thread Mode. 
           Attempting to access NVIC here will cause a BusFault! */
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Administrative Lock.** Privileged mode is the "Administrator" login on a PC. Unprivileged mode is the "Guest" account. Guests can use the apps, but they can't delete the `C:\Windows` folder.

---

### **Summary Table: The State Matrix**

| Current State | Mode | Privilege | Stack Pointer |
| :--- | :--- | :--- | :--- |
| **Main Loop / RTOS Task** | Thread | Privileged OR Unprivileged | MSP OR PSP |
| **ISR / Fault / SysTick** | Handler | ALWAYS Privileged | ALWAYS MSP |

---

### **The "Brain Tattoo" Analogy: The Secure Building**

Imagine a high-security research facility:

1.  **Thread Mode (The Employees):** People working at their desks. 
    *   **Privileged Employee:** Has a master key. Can enter any room and change the thermostat (`__set_CONTROL(0)`).
    *   **Unprivileged Employee:** Only has a key to their own desk (`__set_CONTROL(1)`).
2.  **Handler Mode (The Security Team):** 
    *   When the fire alarm (Interrupt) goes off, the security team arrives. 
    *   They **always** have master keys (Always Privileged).
    *   They use the main emergency elevator (**Always MSP**).

**The Code Link:**
```c
/* The only way for an Unprivileged Employee to get more keys 
   is to call Security (The SVC Exception). */
__asm("SVC #0"); 
```
When the `SVC_Handler` runs, the CPU is in **Handler Mode (Privileged)**. The handler can then modify the `CONTROL` register of the task to give it back its keys.


Here is a visual box/flow diagram illustrating the relationship between **Thread Mode**, **Handler Mode**, and their respective **Privilege Levels** in an ARM Cortex-M processor. 

I've created it using Mermaid syntax, which will render as a nice diagram in most Markdown viewers (like GitHub or your IDE preview).

```mermaid
graph TD
    %% Define Styles
    classDef Reset fill:#f9f,stroke:#333,stroke-width:2px;
    classDef ThreadPriv fill:#d4edda,stroke:#333,stroke-width:2px;
    classDef ThreadUnpriv fill:#f8d7da,stroke:#333,stroke-width:2px;
    classDef Handler fill:#cce5ff,stroke:#333,stroke-width:2px;
    classDef Action stroke:#666,stroke-width:1px,stroke-dasharray: 5 5;

    %% Nodes
    Reset((Power On / Reset)):::Reset
    
    subgraph "Thread Mode (Application Code)"
        Priv[Privileged Level\n(Full Access, MSP or PSP)]:::ThreadPriv
        Unpriv[Unprivileged Level\n(Restricted Access, Usually PSP)]:::ThreadUnpriv
    end
    
    subgraph "Handler Mode (Exceptions / ISRs)"
        Hand[Always Privileged\n(Full Access, ALWAYS MSP)]:::Handler
    end

    %% Flow Paths
    Reset -->|Boots into| Priv
    
    Priv -->|Write CONTROL bit 0 = 1| Unpriv
    
    Unpriv -.->|Hardware Exception \n(e.g., SysTick, External IRQ)| Hand
    Priv -.->|Hardware Exception \n(e.g., SysTick, External IRQ)| Hand
    
    Unpriv -.->|Software Exception \n(SVC Instruction)| Hand
    
    Hand ==>|Return from Exception \n(EXC_RETURN)| Unpriv
    Hand ==>|Return from Exception \n(EXC_RETURN)| Priv
    
    %% Annotations
    Note1["Once Unprivileged, code CANNOT\nswitch back to Privileged by itself.\nIt MUST trigger an exception (SVC)."]
    Unpriv -.- Note1
```

### **ASCII Text Version (In case Mermaid is not available)**

If you prefer a pure text-based box diagram to paste directly into your code comments or raw text files:

```text
+-------------------------------------------------------------+
|                     SYSTEM RESET                            |
+------------------------------+------------------------------+
                               |
                               v
+=============================================================+
|                      THREAD MODE                            |
|                  (Application Code)                         |
|                                                             |
|   +-----------------------+     +-----------------------+   |
|   |   Privileged Level    |     | Unprivileged Level    |   |
|   | - Can access NVIC/MPU |     | - Restricted access   |   |
|   | - Can use MSP or PSP  |     | - Usually uses PSP    |   |
|   +-----------+-----------+     +-----------+-----------+   |
|               |                             ^               |
|               |  Software writes CONTROL[0] |               |
|               +-----------------------------+               |
+=============================================================+
        |                |                           ^   ^
        | Exception      | Exception                 |   |
        | (SysTick/IRQ)  | (SVC Instruction)         |   |
        v                v                           |   |
+=============================================================+
|                      HANDLER MODE                           |
|                 (Interrupts/Exceptions)                     |
|                                                             |
|   +-----------------------------------------------------+   |
|   |                 ALWAYS PRIVILEGED                   |   |
|   |                - Full System Access                 |   |
|   |                - ALWAYS uses MSP                    |   |
|   +-----------------------------------------------------+   |
+=============================================================+
       |                                              |
       +----------------------------------------------+
            Returns via EXC_RETURN (Hardware Magic)
```

### **How to interpret this for an interview:**

1.  **The One-Way Valve:** Point out the path from *Privileged Thread* to *Unprivileged Thread*. Emphasize that software can easily drop privileges by modifying the `CONTROL` register, but it **cannot** set itself back.
2.  **The "Trap Door" (SVC):** To regain privilege (e.g., an RTOS task requesting OS service), the unprivileged code must execute an `SVC` (Supervisor Call) instruction. This acts as a trap door, forcing the CPU into **Handler Mode**, which is *always* privileged. The OS code inside the Handler can then decide if the task is allowed to have its privileges restored.
3.  **The Stack Rule:** Handler mode **never** uses the PSP (Process Stack Pointer). It is forced by hardware to use the MSP (Main Stack Pointer). This ensures that a crashed user task (with a corrupted PSP) cannot crash the system interrupt handlers.