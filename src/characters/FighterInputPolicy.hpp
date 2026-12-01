#pragma once
namespace th123 {

struct InputSnapshot {
    int horizontal;
    int vertical;
    int buttons[6];
};

// Pointer-only fighter input-policy view. Never instantiated or allocated.
class FighterInputPolicyView {
public:
    virtual void slot00();
    virtual int set_action_with_sub(int action, int sub);
    virtual int set_action(int action);
    virtual int select_sequence(int sequence);
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4c();
    virtual void dispatch_input();

    int pack_input();                                                           // 0x0046D950
    void reset_input_snapshot();                                                // 0x0046CAC0
    bool is_at_stage_surface();                                                 // 0x00439850
    unsigned char is_grounded_input();                                          // 0x00463530
    unsigned char front_ready(signed char index);                               // 0x00468E80
    void update_skill_state();                                                  // 0x00483CE0
    unsigned char gate_487890();                                                // 0x00487890
    unsigned char can_use_skill();                                              // 0x004878C0
    unsigned char gate_487900();                                                // 0x00487900
    unsigned char gate_487990();                                                // 0x00487990
    unsigned char gate_487ab0();                                                // 0x00487AB0
    int finalize_command(int action, int window);                               // 0x00487B60
    int finalize_skill(int action, int window);                                 // 0x00487BA0
    short command_window(short key);                                            // 0x00489610
    void consume_skill_card();                                                  // 0x00489660
    void consume_skill_card_5();                                                // 0x00489AC0
    unsigned char gate_489e90(int window, int bypass);                          // 0x00489E90
    unsigned char gate_48a0a0(int window, int override_value);                  // 0x0048A0A0
    unsigned char gate_48a220(int window, int override_value);                  // 0x0048A220
    unsigned char gate_48a380(int window, int bypass, int count, int minimum);  // 0x0048A380
    unsigned char gate_48a470(int window, int bypass, int count, int minimum);  // 0x0048A470
    unsigned char gate_48a560(int window, int bypass, int count);               // 0x0048A560
    unsigned char gate_48a700(int window);                                      // 0x0048A700
    int spawn_owned_object(int, float, float, unsigned char, int, int, int);    // 0x0046EB30
    void call_469c70(int, int, int);                                            // 0x00469C70
};

class FighterInputSequenceView {
public:
    short *at(unsigned index);                                                  // 0x00456C80
};

} // namespace th123
