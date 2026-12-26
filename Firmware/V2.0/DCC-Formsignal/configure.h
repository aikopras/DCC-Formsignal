//******************************************************************************************************
//
// File:      configure.h
// Author:    Aiko Pras
// History:   2026/08/25 V1.0 - Initial version for the Formsignal decoder
//
// Purpose:   Allows the signal and lamp to be adjusted with a handheld, without a 
//            programming track and without knowing any CV numbers.
//
// Adjusting the signal is done by selecting the loco address 7000 + the decoder address, and by
// 5 times pressing F9 (3 x on, 2 x off). The signal is then in configuration mode, and the 
// function keys and the speed knob mean what is described below. Pressing F9 again leaves  
// configuration mode; the decoder shows aspects again, and everything that was not saved is lost.
// If a function key is still on, that happens as soon as it is switched off.
//
// Only one of the function keys F1..F6 is active at a time: the first one that is pressed. If a
// second of these keys is pressed while the first one is still active, it takes over as soon as 
// the first one is released.
//
// When one of the keys F1..F6 becomes active, the speed knob has only effect if it starts at zero,
// or after it is set to zero first. The same holds after the F0 key was pressed to store the
// current setting: the speed knob must first be set to zero before it takes effect again.
//
// Note that a signal with a single arm has no Hp2. Wherever Hp2 is mentioned below, read Hp1.
//
// F2 - against the mechanical stop
// ================================
// Both arms are driven against their stop, and are left there. This is the position in which the
// wire of an arm should be clamped, and it is therefore the first thing to do when a signal is
// mounted. Nothing is saved: the position of the stop is a property of the mechanism, not a
// setting of the decoder.
//
// F3 - the Hp2 position
// =====================
// The arms are raised, and stay there. Turning the speed knob forwards moves both arms a little
// further, backwards a little back; the further the knob is turned, the faster they follow. The
// idea is to continue adjusting the loco speed, until both arms are parallel, at roughly 
// 45 degrees. Note that the arms are adjusted together: what is being set is how far they travel, 
// and that distance is the same for both of them.
// Set the knob back to zero once the arms are where they should be, and press F0 to save.
//
// F4 - how the signal is operated
// ===============================
// The speed knob selects how the prototype of this signal is operated, which decides how the arms
// move. See signal_CVs.h for what each of them looks like:
//   1 = a local motor
//   2 = wired from a remote signal box
//   3 = as 2, but the signalman regrips the lever halfway
// The signal keeps moving between Hp0 and Hp2, so the movement can be judged. Press F0 while the
// knob is still at the scenario that was chosen; it is that scenario which gets saved.
//
// F1 - the speed of the movement
// ==============================
// The signal keeps moving between Hp0 and Hp2. The knob does not set the speed itself, but how far
// it differs from the speed that was saved before: at zero the signal moves at the saved speed,
// and the further the knob is turned the larger the difference. Forwards is faster, backwards
// slower, and at its far end the signal is as fast, or as slow, as the decoder allows.
// A change only takes effect at the next movement, so let the signal move once before judging it.
// Press F0 while the knob is still turned: the speed the signal is moving at is the one that gets
// saved. The signal stands still as long as F0 is on, and resumes at the saved speed once F0 is
// released. Set the speed knob back to zero before turning it again.
//
// F5 and F6 - the brightness of the lamp
// ======================================
// F5 sets the brightness for Hp0 (red), F6 for Hp1 and Hp2 (green). With F6 the signal therefore
// moves to Hp1. Each of the 28 positions of the speed knob gives a fixed brightness: 1 is the
// darkest, 28 the brightest. The direction has no meaning. At zero the brightness does not change.
// The lamp is lit while it is being adjusted, whether it was switched on or not, since there is
// nothing to judge otherwise. Press F0 to save while the knob is still turned: the brightness the
// lamp is lit with is the one that gets saved.
//
// F0 - saving
// ===========
// Saves what was set with the key that is active. Without F0 nothing is kept: releasing a
// function key brings back the values that were saved before. Note that saving is performed 
// when F0 is set to ON. The signal stands still while F0 is on; push the F0 button again to
// release F0 and leave save mode.
//
//******************************************************************************************************
#define F9_ATTEMPTS_REQUIRED    2           // # F9 ON/OFF pushes before configuration mode is entered
#define F9_ATTEMPTS_INTERVAL 3000           // Number of milliseconds for all F9 pushes

#define CONFIG_STEP_TIME      200           // Time between two steps while adjusting

class Configure {

  public:
    bool checkStart(uint8_t F9F12);         // Is F9 pushed ON/OFF the number of ATTEMPTS_REQUIRED?
    void checkConfig();                     // Should be called from the main loop as often as possible

    void setF0F4(uint8_t F0F4);             // Saves the value of F0 .. F4
    void setF5F8(uint8_t F5F8);             // Saves the value of F5 .. F8
    void setF9F12(uint8_t F9F12);           // Saves the value of F9 .. F12
    void setSpeed(uint8_t sp, bool dir);    // Handles the loco speed command

    bool inactive();                        // Helper function to determine if we are in config mode

  // ==================================================================================================
  private:
    typedef enum {
      InActive,                             // Configuration mode has not started yet
      Idle,                                 // Configuration mode active, no key selected
      SetSpeed,                             // F1: the speed of the movement
      DoHome,                               // F2: drive the arms against their stop
      SetMaximum,                           // F3: the Hp2 position, thus totalSteps
      SetScenario,                          // F4: how the signal is operated
      SetLampRed,                           // F5: the lamp's brightness for Hp0
      SetLampGreen                          // F6: the lamp's brightness for Hp1 and Hp2
    } State_t;
    State_t configState = InActive;

    uint8_t F0F4 = 0;                       // Local copy from the locoCmd object
    uint8_t F5F8 = 0;                       // Local copy
    uint8_t F9F12 = 0;                      // Local copy
    uint8_t locoSpeed = 0;                  // Local copy
    bool locoDirection = 0;                 // Local copy - True = Forward / False = Reverse

    uint8_t aspectBeforeConfig;             // What the signal was showing when F9 was pressed

    bool locoSpeedValid = true;             // Invalid after save (F0), reset after locoSpeed = 0
    bool restoreSettings = false;           // F1..F6 was released: doIdle() reads the CVs back, once in Hp0
    
    void doIdle();                          // Selection between F1..F6

    // routines for each state
    void doSetSpeed();                      // F1
    void doHome();                          // F2
    void doSetMaximum();                    // F3
    void doSetScenario();                   // F4
    void doSetLamp(bool key, uint8_t aspect);   // F5 and F6

    bool functionIsActive(bool key);        // Common code for the F1..F6 functions
    bool stepIsDue();                       // Common code for the F2 and F3 functions. Checks millis()

    unsigned long lastConfigTime = 0;       // Used by doSetMaximum and doHome

    // For entering configuration mode
    uint8_t F9_AttemptsLeft = F9_ATTEMPTS_REQUIRED;
    unsigned long F9_TimeFirstPush = 0;
};


