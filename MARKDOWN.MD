Here is the **"Master Blueprint"** (Software Requirement Specification - SRS) written in professional, high-level English. This is structured exactly as a Lead Software Architect would write it for a development team or an AI.

You can copy this entire text and provide it to any AI, and it will immediately understand the massive scale, the architecture, and the premium quality required for your project.

---

# 👑 The Comprehensive Engineering Blueprint: Fakhama Tracker

## 1. Vision & Scope

* **Official Name:** Fakhama Tracker.
* **Category:** Productivity Tracker & RPG (Role-Playing Game) Utility.
* **Core Objective:** To transform standard computer work into a luxurious, highly engaging, and gamified experience. It provides users with absolute control over their time tracking, UI customization, and privacy, while motivating them through a built-in RPG progression system.

---

## 2. Architecture & Tech Stack

* **Framework:** WinUI 3 (Windows App SDK) for a modern, native Windows 11 feel.
* **Design Pattern:** MVVM (Model-View-ViewModel) to strictly separate the UI design from the background logic, ensuring the app remains lightweight and never freezes.
* **Database:** SQLite. A fully local, encrypted database capable of storing millions of time-log entries without any performance drops.
* **Configuration Storage:** Local JSON files for dynamic loading of User Preferences, Themes, and Language localization.

---

## 3. The Smart Tracking Engine (Core Logic)

This is the silent background engine that monitors productivity without draining system resources (RAM/CPU):

* **Foreground Window Polling:** Utilizing Win32 APIs to read the "Active Window Title" every 3 to 5 seconds. It does *not* record the screen to ensure absolute privacy. (e.g., reading `Visual Studio Code` or `Google Chrome - YouTube`).
* **Auto-Categorization Algorithm:** * The engine references an internal dictionary.
* Keywords like `Code`, `Studio`, or `Figma` classify the time as **(Work/Productive)**.
* Keywords like `Steam`, `Minecraft`, or `Netflix` classify the time as **(Entertainment)**.
* Users can manually override and assign custom categories to specific apps.


* **Smart AFK (Away From Keyboard) Detection:**
* Monitors global mouse movement and keystrokes.
* If no input is detected for a customizable threshold (e.g., 5 minutes), the timer automatically pauses to prevent inflated, fake statistics.



---

## 4. Gamification & RPG System (The Prestige System)

To maintain long-term user motivation, the app features an integrated progression system:

### A. Career Paths (Classes)

Upon first launch, the user selects their primary "Identity":

1. **The Dev God (Programmers):** Earns bonus XP when IDEs and terminals are active.
2. **The Visionary (Designers/Editors):** Earns bonus XP for Adobe Creative Cloud or 3D rendering software.
3. **The Scholar (Students/Researchers):** Earns bonus XP for document processors, PDFs, and educational websites.

### B. The XP (Experience Points) Logic

* 1 minute of focused work = 10 XP.
* **Flow State Multiplier:** Working for 2 continuous hours without opening an "Entertainment" app triggers a 1.5x XP multiplier.

### C. Ranks & Milestone Badges

* **Ranks (Based on total hours logged):**
* Lvl 1-10: Novice.
* Lvl 11-30: The Grinder.
* Lvl 31-50: The Professional.
* Lvl 50+: **The Fakhama Legend**.


* **Badges (Achievement Unlocks):**
* *The Night Owl:* Working for 3+ hours past midnight.
* *Absolute Focus:* Zero distractions for 4 consecutive hours.
* *The Streak:* Hitting the daily productivity goal for 7 consecutive days (unlocks a flame border around the avatar).



---

## 5. The Infinity Theme Engine

The UI is not static; it adapts to the user's mood and preferences:

* **Visual Effects:** Deep integration of **Mica Alt** and **Acrylic Brush** to give the app a frosted-glass transparency that blends with the user's desktop wallpaper.
* **Premium Presets:**
1. **Midnight Gold:** Deep pitch black with glowing metallic gold accents.
2. **Cyber Hacking:** Dark background with high-contrast, glowing neon green elements.
3. **Arctic Minimal:** Pure snow white with soft shadows and subtle sky-blue accents.
4. **Crimson Blood:** Dark grey with aggressive red highlights for intense work sessions.


* **Custom Theme Builder:**
* A built-in UI panel allowing users to input exact **HEX Codes** for:
* `Primary Background Color`
* `Accent/Button Color`
* `Text Color`
* `Mica Transparency Level` (Slider from 0% to 100%).





---

## 6. UI / UX Flow (The 5 Main Views)

Smooth transitions (EntranceThemeTransition) are required between all pages:

1. **The Dashboard:** Features a massive centralized Radial Gauge indicating the daily goal progress. Includes a prominent "Deep Focus Mode" toggle button.
2. **The Profile:** Displays the user avatar with dynamic borders matching their current Rank. Showcases unlocked Badges like a trophy cabinet, along with the XP progress bar.
3. **Deep Analytics:**
* **Activity Heatmap:** A GitHub-style contribution graph showing productive days (dark green) vs. lazy days (light green).
* **Peak Performance Graph:** A line chart showing the time of day the user is most productive.


4. **The Store & Customization:** The hub for selecting/building themes and equipping badges.
5. **Settings:** Privacy controls, data export (CSV/PDF), and app preferences.

---

## 7. Dynamic Localization (Polyglot System)

* **JSON-Based Translation:** UI text is dynamically fetched from `en.json`, `ar.json`, etc.
* **Auto-RTL/LTR Switching:** Selecting Arabic instantly flips the entire UI layout (sidebar moves to the right, animations reverse) without needing to restart the app.
* **Font Fallback Strategy:** Automatically switches to `Segoe UI Variable` for English and premium fonts like `Cairo` or `Tajawal` for Arabic to maintain the luxurious feel.

---

## 8. Security & Privacy Manifesto

* **100% Offline First:** Absolutely no telemetry, no cloud syncing, and no external servers. User data belongs to the user and stays on their local drive.
* **Anti-Spyware Guarantee:** The engine does not take screenshots and does not include any keylogging mechanisms. It strictly reads the high-level process window titles.

---

### 💡 How to use this document:

Whenever you want to start coding a specific part, you can give this text to an AI and say:
*"Read this project blueprint. Now, I want to write the C# code for section [Number/Name]. Keep the code aligned with the architecture and premium quality described here."*

**Would you like to save this, or are you ready to start building the first actual component together?**