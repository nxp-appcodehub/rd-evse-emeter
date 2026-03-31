import serial

import metrology_defines_pb2
import evse_defines_pb2  # Generated from your .proto file
import message_descriptor_pb2  # Generated from your .proto file
import types_pb2  # Generated from your .proto file

import threading

from google.protobuf.internal.encoder import _VarintBytes
import time
from cobs import cobs
from datetime import datetime
from google.protobuf.json_format import MessageToJson
from types_pb2 import Empty

WRITE_DELAY_SMALL = 0.1
WRITE_DELAY = 1
WRITE_LOOP = True
PRINT_CRC_DEBUG = True
PRINT_COBS_DEBUG = True
PRINT_SEND_ENABLE = True
PRINT_RCV_ENABLE = True
PRINT_COBS_FLAG = "[COBS]"
PRINT_SEND_FLAG = "[SEND]"
PRINT_RCV_FLAG = "[RCV]"
PRINT_CRC_FLAG = "[CRC]"
UART_PORT = "COM37"

def initialize_serial(port=UART_PORT):
    """Initialize serial connection"""
    global ser
    try:
        if ser and ser.is_open:
            ser.close()
        ser = serial.Serial(port, 115200, timeout=None)
        return True
    except Exception as e:
        print(f"Failed to initialize serial: {e}")
        ser = None
        return False

# Create a lock for serial access
serial_lock = threading.Lock()

# Open the serial port
# ser = serial.Serial(UART_PORT, 115200, timeout=None)
ser = None
def debug_print(message, prefix="[INFO]", end="\n"):

    if prefix == PRINT_COBS_FLAG and PRINT_COBS_DEBUG == True:
        print(f"{prefix} {message}", end=end)
    elif prefix == PRINT_SEND_FLAG and PRINT_SEND_ENABLE == True:
        print(f"{prefix} {message}", end=end)
    elif prefix == PRINT_RCV_FLAG and PRINT_RCV_ENABLE == True:
        print(f"{prefix} {message}", end=end)
    elif prefix == PRINT_CRC_FLAG and PRINT_CRC_DEBUG == True:
        print(f"{prefix} {message}", end=end)


def create_CRC(data: bytes) -> int:

    hex_string = ' '.join(f'{byte:02X}' for byte in data)
    debug_print(f"Data to compute CRC: {hex_string}", prefix = PRINT_CRC_FLAG)
    crc = 0xFFFFFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            mask = -(crc & 1)
            crc = (crc >> 1) ^ (0xEDB88320 & mask)
    crc = ~crc & 0xFFFFFFFF
    debug_print(f"Crc calculated: {str(crc)}", prefix = PRINT_CRC_FLAG)
    return crc


def create_set_CP_State():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_CP_STATE
    msg.message.request.cp_state = evse_defines_pb2.ControlPilot_StateA
    return msg

def create_stop_charging():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_CHARGE_STATE
    msg.message.request.charge_state = evse_defines_pb2.StopCharge
    return msg

def create_start_charging():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_CHARGE_STATE
    msg.message.request.charge_state = evse_defines_pb2.StartCharge
    return msg

def create_block_charging():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_ALLOW_CHARGE
    msg.message.request.allow_charge = evse_defines_pb2.ChargeDisable
    return msg

def create_allow_charging():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_ALLOW_CHARGE
    msg.message.request.allow_charge = evse_defines_pb2.ChargeEnable
    return msg

def create_get_allow_charge():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.GET_ALLOW_CHARGE
    return msg

def create_get_charging():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.GET_CHARGE_STATE

    return msg

#def Serialized 
def create_metrology_get_pp():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PP_STATE
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_get_cp():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_CP_STATE
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_gfci_state():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_GFCI_STATE
   # msg.message.request.no_data.CopyFrom(Empty())
    
    return msg
def create_metrology_cp_value():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_CP_VALUE
   # msg.message.request.no_data.CopyFrom(Empty())
    
    return msg


def create_voltage_high_limit():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    msg.message.request.command_id = types_pb2.SET_VOLTAGE_HIGH_LIMIT
    msg.message.request.voltage_high_limit.data.data_phase1 = 210.1
    msg.message.request.voltage_high_limit.data.data_phase2 = 210.1
    msg.message.request.voltage_high_limit.data.data_phase3 = 210.1
    return msg

def create_metrology_get_pwm():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PWM
    msg.message.request.no_data.CopyFrom(Empty())
    
    return msg

def create_metrology_set_pwm(pwm_value):
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_PWM
    create_metrology_set_pwm.pwm = pwm_value #(create_metrology_set_pwm.pwm + 50 ) % 101
    msg.message.request.pwm_value.pwm_value = create_metrology_set_pwm.pwm
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg
# create_metrology_set_pwm.pwm = 100

def create_metrology_get_pwm_ms():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PWM_MS
   # msg.message.request.no_data.CopyFrom(Empty())
    
    return msg

def create_metrology_set_pwm_ms(pwm_ms_value):
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_PWM_MS
    msg.message.request.pwm_ms_value.pwm_value = pwm_ms_value
    return msg
   # msg.message.request.no_data.CopyFrom(Empty())

def create_get_fault():

    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_FAULT_VALUE
    msg.message.request.no_data.CopyFrom(Empty())   
    return msg

def create_clear_faults():

    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_CLEAR_FAULTS
    msg.message.request.no_data.CopyFrom(Empty())   
    return msg

def create_get_classB_fault():

    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_FAULT_DETAILED_CLASS_B
    msg.message.request.no_data.CopyFrom(Empty())   
    return msg

def create_get_app_fault():

    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_FAULT_DETAILED_APP
    msg.message.request.no_data.CopyFrom(Empty())   
    return msg

def create_metrology_get_gfci():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_GFCI_STATE
    msg.message.request.no_data.CopyFrom(Empty())
    
    return msg

def create_metrology_get_cp_value():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_CP_VALUE
   # msg.message.request.no_data.CopyFrom(Empty())
    
    return msg

# def create_metrology_get_relay():
#     msg = message_descriptor_pb2.EMeterMessageCRC()
    
#     msg.message.request.command_id = types_pb2.GET_RELAY_STATE
#    # msg.message.request.no_data.CopyFrom(Empty())
    
#     return msg

def create_metrology_set_relay_open():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_RELAY_STATE
    msg.message.request.relay_state = evse_defines_pb2.RelayOpen
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_set_relay_close():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_RELAY_STATE
    msg.message.request.relay_state = evse_defines_pb2.RelayClosed
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_get_relay():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_RELAY_STATE
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg


def create_metrology_get_pwm():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PWM
    # msg.message.request.no_data.CopyFrom(Empty())

    return msg

def create_metrology_power_direction():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_POWER_DIRECTION
   # msg.message.request.no_data.CopyFrom(Empty())   
    return msg

def create_metrology_apparent_power():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PRESENT_APPARENT_POWER
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_reactive_power():
    msg = message_descriptor_pb2.EMeterMessageCRC()
     
    msg.message.request.command_id = types_pb2.GET_PRESENT_REACTIVE_POWER
   #msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_active_power():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PRESENT_ACTIVE_POWER
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_power():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PRESENT_POWER
   # msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_voltage():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PRESENT_VOLTAGE
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_current():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_PRESENT_CURRENT
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_metrology_index():
    msg = message_descriptor_pb2.EMeterMessageCRC()

    msg.message.request.command_id = types_pb2.GET_ENERGY_INDEX
    msg.message.request.no_data.CopyFrom(Empty())
    return msg
def create_metrology():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.GET_METROLOGY_ALL
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_set_heartbeat_disable():
    msg = message_descriptor_pb2.EMeterMessageCRC()    
    msg.message.request.command_id = types_pb2.SET_ADVERTISE_FREQ
    msg.message.request.advertise_freq = types_pb2.AdvertiseFreq_Disable
    return msg

def create_set_heartbeat_4S():
    msg = message_descriptor_pb2.EMeterMessageCRC()    
    msg.message.request.command_id = types_pb2.SET_ADVERTISE_FREQ
    msg.message.request.advertise_freq = types_pb2.AdvertiseFreq_4s
    return msg

def create_get_heartbeat():
    msg = message_descriptor_pb2.EMeterMessageCRC()    
    msg.message.request.command_id = types_pb2.GET_ADVERTISE_FREQ
    return msg

def create_set_timestamp():
    msg = message_descriptor_pb2.EMeterMessageCRC()    
    msg.message.request.command_id = types_pb2.SET_TIMESTAMP
    msg.message.request.unix_time = int(time.time())
    return msg

def create_get_timestamp():
    msg = message_descriptor_pb2.EMeterMessageCRC()    
    msg.message.request.command_id = types_pb2.GET_TIMESTAMP
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

def create_broken_message():
    msg = message_descriptor_pb2.EMeterMessageCRC()
    
    msg.message.request.command_id = types_pb2.SET_METROLOGY_ALL
    return msg

def create_get_temperature():
    msg = message_descriptor_pb2.EMeterMessageCRC()  
    msg.message.request.command_id = types_pb2.GET_TEMPERATURE
    msg.message.request.no_data.CopyFrom(Empty())
    return msg

# Create and populate the message

# original_data = data = bytes([0x08, 0x01, 0x12, 0x30, 0x0A, 0x02, 0x18, 0x01, 0x2A, 0x2A, 0x08, 0x30, 0x82, 0x03, 0x25, 0x0A, 0x02, 0x0A, 0x00, 0x12, 0x11, 0x0A, 0x0F, 0x0D, 0x00, 0x00, 0x66, 0x43, 0x15, 0x00, 0x00, 0x66, 0x43, 0x1D, 0x00, 0x00, 0x66, 0x43, 0x1A, 0x0C, 0x0A, 0x02, 0x0A, 0x00, 0x12, 0x02, 0x0A, 0x00, 0x1A, 0x02, 0x0A])
# print ("Encoded:",' '.join(f'{byte:02X}' for byte in cobs.encode(original_data)))

operations_once = [
    create_set_heartbeat_disable,
    create_start_charging,
    create_get_charging,
    lambda: create_metrology_set_pwm(50),
]
operations_fail = [
    create_broken_message,
    create_set_CP_State,
]
operations_custom = [
    create_metrology_index,
    create_metrology
]
operations = [
            lambda: create_metrology_set_pwm(50),
                create_metrology, 
              create_metrology_current, 
              create_metrology_voltage, 
              create_metrology_power, 
              create_metrology_active_power,
              create_metrology_apparent_power,
              create_metrology_reactive_power, 
              create_metrology_power_direction,
              create_metrology_get_cp,
              create_metrology_get_cp_value,
              create_metrology_get_gfci,
              create_metrology_get_pp,
              create_metrology_get_pwm,
              create_metrology_get_pwm_ms,
              lambda: create_metrology_set_pwm_ms(500),
             create_voltage_high_limit,
             create_metrology_get_relay,
             create_metrology_set_relay_open,
            create_metrology_set_relay_close,
             create_metrology_get_pwm,        
            #   create_metrology_set_relay,
              create_metrology_get_pwm_ms,
            create_set_heartbeat_disable,
              create_get_heartbeat,
              create_set_heartbeat_4S,
              create_get_heartbeat,
            create_get_timestamp,
          create_set_timestamp,

                create_metrology_set_relay_open,
    create_metrology_get_relay,
    create_metrology_set_relay_close,
    create_metrology_get_relay,
        
           create_metrology_get_cp,
           create_metrology_cp_value,
           create_get_app_fault,
           create_clear_faults,
           create_get_fault,
        
        create_block_charging,
        create_get_charging,
        create_get_allow_charge,
        create_allow_charging, 
        create_start_charging,
        create_stop_charging,
           create_get_fault,
           create_get_charging,
              ]

operations_test = [
    create_metrology_set_pwm_ms,
    create_metrology_get_pwm_ms,
    create_metrology_get_cp,
    create_metrology_cp_value,
    create_metrology_get_cp_value,
]
operations_relay = [
    create_metrology_set_relay_open,
    create_metrology_get_relay,
    create_metrology_set_relay_close,
    create_metrology_get_relay,
]

def add_message_id(msg: message_descriptor_pb2.EMeterMessageCRC) -> None:
    add_message_id.msg_id = (add_message_id.msg_id + 1) % 0xFFFFFFFF
    msg.message.msg_id = add_message_id.msg_id
add_message_id.msg_id = 0

def calculate_msg_crc(msg : message_descriptor_pb2.EMeterMessageCRC) -> None:
    msg.crc = 0
    msg_to_perform_crc = msg.SerializeToString()
    msg.crc = create_CRC(msg_to_perform_crc)

def reader():
    global ser
    
    while True:
        try:
            if not ser or not ser.is_open:
                time.sleep(0.1)
                continue
                
            is_message_ok = False
            msg = message_descriptor_pb2.EMeterMessageCRC()

            with serial_lock:
                if ser.in_waiting > 0:
                    raw = ser.read_until(b'\x00')  # COBS packets end with 0x00
                    debug_print(f"RCV Size of encoded message: {len(raw)}",prefix = PRINT_RCV_FLAG)
                    
                    hex_string = ' '.join(f'{byte:02X}' for byte in raw)
                    debug_print(f"RCV Encoded: {hex_string}", prefix = PRINT_RCV_FLAG)
                    try:
                        decoded = cobs.decode(raw[:-1])  # Remove the trailing 0x00
                    except cobs.DecodeError:
                        debug_print(f"Fail decode", prefix = PRINT_COBS_FLAG)
                        is_message_ok = False
                    else:
                        hex_string = ' '.join(f'{byte:02X}' for byte in decoded)
                        debug_print(f"RCV Decoded: {hex_string}", prefix = PRINT_COBS_FLAG)
                        msg.ParseFromString(decoded)
                        rcv_CRC = msg.crc
                        msg.crc = 0
                        msg_to_perform_crc = msg.SerializeToString()
                        msg.crc = rcv_CRC 
                        calculated_crc = create_CRC(msg_to_perform_crc)
                        if calculated_crc == rcv_CRC:
                            print(MessageToJson(msg, always_print_fields_with_no_presence=True, indent=2))
                            is_message_ok = True
                        else:
                            print("RCV ERROR fail to check the CRC. Expected " + str(calculated_crc) +" RCV " + str(rcv_CRC))

            if (is_message_ok):
                # if msg.message.WhichOneof("message_payload") == "emeter_respond":
                    
                if msg.message.WhichOneof("message_payload") == "request":
                    print ("Message request")
                    msg.message.metadata.correlation_id = msg.message.msg_id
                    msg.message.respond.command_id = msg.message.request.command_id
                    msg.message.respond.no_data.CopyFrom(Empty())
                    calculate_msg_crc(msg)
                    
                    
                    data = msg.SerializeToString()
                    print("SEND Decoded:", ' '.join(f'{byte:02X}' for byte in data))
                    encoded = cobs.encode(data)
                    packet = encoded + b'\x00'

                    print("SEND Encoded:", ' '.join(f'{byte:02X}' for byte in packet))
                    print(MessageToJson(msg, always_print_fields_with_no_presence=True, indent=2))
                    with serial_lock:
                        if ser and ser.is_open:
                            ser.write(packet)
                print ("Message type " + msg.message.WhichOneof("message_payload") )
                
        except (serial.SerialException, OSError, PermissionError) as e:
            print(f"Reader error: {e}")
            time.sleep(1)  # Wait before retrying
        except Exception as e:
            print(f"Unexpected reader error: {e}")
            time.sleep(0.1)

def handle_transfer(msg):

    global ser
    
    # Check if serial connection exists and is open
    if not ser:
        raise RuntimeError("Serial connection not initialized")
    
    if not ser.is_open:
        raise RuntimeError("Serial connection is not open")
    
    add_message_id(msg)
    calculate_msg_crc(msg)

    # Serialize to bytes
    
    data_serialized = msg.SerializeToString()
    hex_string = ' '.join(f'{byte:02X}' for byte in data_serialized)
    debug_print(f"Data serialized: {hex_string}", prefix = PRINT_SEND_FLAG)

    # Do the encoding and the frameing
    encoded = cobs.encode(data_serialized)
    packet = encoded + b'\x00'
    hex_string = ' '.join(f'{byte:02X}' for byte in packet)
    debug_print(f"Data encoded: {hex_string}", prefix = PRINT_SEND_FLAG)

    print(MessageToJson(msg, always_print_fields_with_no_presence=True, indent=2))
    with serial_lock:
        ser.write(packet)
        ser.flush()

def writer():
  #  ser.write(len(data).to_bytes(2, 'big'))  # Send length first
    global ser
    
    if not ser:
        if not initialize_serial():
            print("Failed to initialize serial connection")
            return
    # execute only once

    for functions in operations_once:
        msg = functions()
        handle_transfer(msg)
        time.sleep(WRITE_DELAY_SMALL)

    while True:
        for functions in operations_custom:
            msg = functions()
            handle_transfer(msg)
            time.sleep(WRITE_DELAY)

        if WRITE_LOOP == False:        
            break

        
# read_thread = threading.Thread(target=reader, daemon=True)
# write_thread = threading.Thread(target=writer, daemon=True)

# # Start threads
# read_thread.start()
# write_thread.start()


# # Keep the main thread alive
# try:
#     while True:
#         time.sleep(1)
# except KeyboardInterrupt:
#     ser.close()
#     print("Serial closed.")

if __name__ == "__main__":
    read_thread = threading.Thread(target=reader, daemon=True)
    write_thread = threading.Thread(target=writer, daemon=True)

    # Start threads
    read_thread.start()
    write_thread.start()


    # Keep the main thread alive
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        if ser:
            ser.close()
            print("Serial closed.")
        else:
            print("Failed to initialize serial connection")