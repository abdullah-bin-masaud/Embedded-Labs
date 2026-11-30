"""
Software Simulator for PIC18 Bi-Directional Optical Attendance Gate.
"""
import time


class AttendanceGateSimulator:
    def __init__(self):
        self.occupancy = 0
        self.total_in = 0
        self.total_out = 0
        self.eeprom_log = []

    def simulate_person_entering(self, person_name: str):
        print(f"[*] {person_name} approaching entrance...")
        # Step 1: Breaks Beam A
        print("    -> Beam A tripped (Outer door)")
        time.sleep(0.05)
        # Step 2: Breaks Beam B
        print("    -> Beam B tripped (Inner door) [ENTRY CONFIRMED]")
        self.occupancy += 1
        self.total_in += 1
        self.eeprom_log.append({"event": "ENTRY", "name": person_name, "occupancy": self.occupancy})
        print(f"    [HEADCOUNT UPDATE] Inside Room: {self.occupancy} (Total Entered: {self.total_in})")

    def simulate_person_exiting(self, person_name: str):
        print(f"[*] {person_name} approaching exit...")
        # Step 1: Breaks Beam B
        print("    -> Beam B tripped (Inner door)")
        time.sleep(0.05)
        # Step 2: Breaks Beam A
        print("    -> Beam A tripped (Outer door) [EXIT CONFIRMED]")
        if self.occupancy > 0:
            self.occupancy -= 1
        self.total_out += 1
        self.eeprom_log.append({"event": "EXIT", "name": person_name, "occupancy": self.occupancy})
        print(f"    [HEADCOUNT UPDATE] Inside Room: {self.occupancy} (Total Exited: {self.total_out})")


if __name__ == "__main__":
    gate = AttendanceGateSimulator()
    print("==================================================================")
    print("  PIC18 AUTOMATED ATTENDANCE GATE SIMULATION")
    print("==================================================================")

    gate.simulate_person_entering("Student 101")
    gate.simulate_person_entering("Student 102")
    gate.simulate_person_entering("Student 103")
    gate.simulate_person_exiting("Student 101")

    print("\n[EEPROM AUDIT LOG DUMP]")
    for item in gate.eeprom_log:
        print(f"  Event: {item['event']:<6} | Subject: {item['name']:<12} | Room Occupancy: {item['occupancy']}")
