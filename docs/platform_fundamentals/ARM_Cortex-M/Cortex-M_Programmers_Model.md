### **ARM Cortex-M Programmer's Model: General & Special Registers**

The Programmer's Model is the software's view of the CPU. It consists of the "dashboard" registers you use to control execution, manage memory, and handle safety.

---

### **1. R13: The Stack Pointer (MSP & PSP)**

*   **What it is:** A 32-bit register pointing to the top of the current stack. Cortex-M has two: **MSP** (Main Stack Pointer) for OS/Interrupts and **PSP** (Process Stack Pointer) for user tasks.
*   **Why it is needed:** To manage local variables and function calls. Without it, the CPU would lose track of its "scratchpad" memory every time a function is called.
*   **How it works:** It is a "Full Descending" pointer. When you push data, it decrements the address *before* writing.
*   **Embedded C Code:**
    ```c
    /* CMSIS intrinsic to switch from MSP to PSP for a task */
    void switch_to_user_task(uint32_t task_stack_start) {
        __set_PSP(task_stack_start);    /* Set Process Stack address */
        __set_CONTROL(0x02);           /* Bit 1: Switch to PSP */
        __ISB();                       /* Instruction Sync Barrier */
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Plate Dispenser.** MSP is the dispenser used by the kitchen (OS), and PSP is the one used by the customers (Tasks). You can only interact with the plate on top.

---

### **2. R14: The Link Register (LR)**

*   **What it is:** Stores the return address when a function is called via the `BL` (Branch with Link) instruction.
*   **Why it is needed:** So the CPU knows where to go back after a function finishes. Without LR, every function would be a "one-way street."
*   **How it works:** When `BL` is executed, the hardware automatically copies the address of the *next* instruction into R14. On function exit, `BX LR` copies R14 back into the Program Counter.
*   **Embedded C Code:**
    ```c
    /* Observation of LR during an exception (EXC_RETURN) */
    void HardFault_Handler(void) {
        register uint32_t lr_val;
        __asm volatile ("mov %0, lr" : "=r" (lr_val));
        if (lr_val == 0xFFFFFFFD) {
            /* LR holds a special code: we returned to Thread mode using PSP */
        }
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Breadcrumb.** Before you enter a room (function), you drop a breadcrumb at the door (LR). When you are done, you follow the breadcrumb back to the hallway.

---

### **3. R15: The Program Counter (PC)**

*   **What it is:** Holds the address of the instruction currently being fetched.
*   **Why it is needed:** It is the "Engine" of execution. It tells the CPU exactly what to do next.
*   **How it works:** In the ARM pipeline, the PC usually points to the instruction `Address + 4` due to the fetch-decode-execute stages.
*   **Embedded C Code:**
    ```c
    /* Reading PC to determine current code location for logging */
    uint32_t get_pc(void) {
        uint32_t pc_val;
        __asm volatile ("mov %0, pc" : "=r" (pc_val));
        return pc_val;
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Reading Finger.** As you read a book, your finger points to the next word. If you jump to a new page (Branch), your finger moves to that new location.

---

### **4. xPSR: Program Status Register**

*   **What it is:** A 32-bit register combining three sub-registers (APSR, IPSR, EPSR) that store ALU flags (Zero, Negative, Carry) and the current exception number.
*   **Why it is needed:** For conditional logic. `if (a == b)` works by the CPU checking the **Z (Zero)** flag in the xPSR after a subtraction.
*   **How it works:** Updated automatically by instructions with the `S` suffix (e.g., `ADDS`).
*   **Embedded C Code:**
    ```c
    /* Checking if the Zero flag is set after an operation */
    void check_zero_flag(void) {
        uint32_t psr = __get_xPSR();
        if (psr & (1 << 30)) { /* Bit 30 is the 'Z' flag */
            /* The last comparison resulted in zero */
        }
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Scoreboard.** It doesn't play the game; it just records if the last play was a win (Zero), a loss (Negative), or a tie.

---

### **5. PRIMASK: Interrupt Mask Register**

*   **What it is:** A 1-bit register that, when set to 1, disables all configurable interrupts.
*   **Why it is needed:** To create **Critical Sections**. It prevents an interrupt from firing while you are modifying a shared global variable.
*   **How it works:** It raises the current execution priority to `0`, blocking all user interrupts (priority 0-255).
*   **Embedded C Code:**
    ```c
    void critical_operation(void) {
        __disable_irq(); /* Sets PRIMASK = 1 */
        shared_resource++;
        __enable_irq();  /* Sets PRIMASK = 0 */
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Do-Not-Disturb Sign.** You hang it on the door when you are in a private meeting so no one can barge in.

---

### **6. BASEPRI: Base Priority Mask**

*   **What it is:** A register that masks interrupts with priority level equal to or lower (higher number) than the value set.
*   **Why it is needed:** Selective blocking. You can block low-priority UI interrupts while still allowing high-priority motor-control interrupts to fire.
*   **How it works:** If BASEPRI is set to `0x80`, any interrupt with priority `0x81` or higher is blocked.
*   **Embedded C Code:**
    ```c
    /* Block all interrupts with priority 0x80 or lower */
    void block_low_priority(void) {
        __set_BASEPRI(0x80); 
        /* High priority IRQs (0x00-0x7F) can still interrupt us */
    }
    ```
*   **Mental Model / Brain Tattoo:** **The VIP Bouncer.** The bouncer only lets people with a "Priority 1" badge into the club, while everyone else has to wait outside.

---

### **7. FAULTMASK: Fault Mask Register**

*   **What it is:** A 1-bit register that disables all interrupts *except* the Non-Maskable Interrupt (NMI). It even blocks HardFaults.
*   **Why it is needed:** For extreme error-handling scenarios where you cannot afford *any* interruption, even a system fault.
*   **How it works:** Raises priority to `-1`. 
*   **Embedded C Code:**
    ```c
    void emergency_shutdown(void) {
        __set_FAULTMASK(1); /* Total Lockdown */
        /* Perform sensitive flash write or shutdown */
        __set_FAULTMASK(0);
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Panic Button.** It initiates a total lockdown of the building. No one gets in or out until the emergency is cleared.

---

### **8. CONTROL Register**

*   **What it is:** A register that controls which Stack Pointer is active (MSP vs PSP) and the privilege level (Privileged vs Unprivileged).
*   **Why it is needed:** Security and RTOS task isolation. It prevents a "Guest" task from accessing "Administrator" registers.
*   **How it works:** Bit 0: Privilege level; Bit 1: Stack selection; Bit 2: FPU state.
*   **Embedded C Code:**
    ```c
    /* Checking if the CPU is currently in Privileged mode */
    void check_privilege(void) {
        uint32_t ctrl = __get_CONTROL();
        if (!(ctrl & 0x01)) {
            /* We are in Privileged mode */
        }
    }
    ```
*   **Mental Model / Brain Tattoo:** **The Keycard.** It determines which floors of the building you are allowed to visit and which elevator (MSP/PSP) you can use.