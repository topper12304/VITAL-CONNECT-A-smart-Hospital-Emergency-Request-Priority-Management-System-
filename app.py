import subprocess
from flask import Flask, render_template, request, redirect, url_for

app = Flask(__name__)

# Aapki C executable file ka naam. Ensure karein ki hms.exe is folder mein hai.
C_EXECUTABLE = './hms.exe' 

def run_hms_command(input_sequence):
    """
    C program (hms.exe) ko chalaata hai aur command sequence (user input) bhejta hai.
    """
    try:
        # Popen C program ko start karta hai aur input/output streams ko handle karta hai
        process = subprocess.Popen(
            C_EXECUTABLE,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True 
        )

        # Input data ko C program tak bhejna
        # Timeout rakha gaya hai taki agar C program hang ho toh Flask crash na ho
        stdout, stderr = process.communicate(input=input_sequence, timeout=10)
        
        # Check return code: 13 is the manual exit code in C, 0 is success
        if process.returncode != 0 and process.returncode != 13: 
             return f"Error running C program (Code: {process.returncode}): {stderr}"
        
        return stdout

    except FileNotFoundError:
        return f"ERROR: C executable '{C_EXECUTABLE}' not found. Please compile your C code first."
    except subprocess.TimeoutExpired:
        process.kill()
        return "ERROR: C program took too long to execute (Timeout). Check C program for infinite loop."
    except Exception as e:
        return f"An unexpected error occurred: {e}"

@app.route('/')
def index():
    """Default route: Homepage dikhata hai."""
    return render_template('index.html')

@app.route('/add_patient', methods=['POST'])
def add_patient():
    """Patient ko add karne ke liye data C backend ko bhejta hai."""
    
    # 1. HTML form se data lena
    name = request.form.get('name')
    age = request.form.get('age')
    severity = request.form.get('severity')
    disease = request.form.get('disease')

    # 2. C program ke liye input sequence banana (Menu choice 1)
    # Note: C program ko 13 (Exit) ke saath terminate karna zaroori hai.
    input_data = (
        "1\n"                 # Menu choice: 1 (Add Patient)
        f"{name}\n"           # Name
        f"{age}\n"            # Age
        f"Unknown\n"          # Gender (Form se input leni chahiye)
        f"{disease}\n"        # Disease
        f"9999999999\n"       # Contact (Form se input leni chahiye)
        f"{severity}\n"       # Severity
        "13\n"                # Final choice: 13 (Exit system)
    )
    
    # C program run karna
    output = run_hms_command(input_data)
    
    # Message wapas index page par bhejna
    if "SUCCESS: Patient" in output:
        msg = f"Patient '{name}' added successfully to the queue and saved."
    else:
        msg = f"Operation Failed or System Error. Check System Output below."

    return render_template('index.html', message=msg, c_output=output)

@app.route('/display_patients', methods=['POST'])
def display_patients():
    """Patients ki list C program se fetch karta hai."""
    
    # 1. C program ke liye input sequence banana (Menu choice 2 -> 1)
    input_data = (
        "2\n"               # Menu choice: 2 (Display Patients)
        "1\n"               # Sub-choice: 1 (Display All Patients)
        "13\n"              # Final choice: 13 (Exit system)
    )
    
    # C program run karna
    output = run_hms_command(input_data)
    
    msg = "Emergency Queue Displayed (Check System Output below)"
    return render_template('index.html', message=msg, c_output=output)

@app.route('/discharge_patient', methods=['POST'])
def discharge_patient():
    """Patient ko discharge karne ke liye C backend ko data bhejta hai (Menu 4)."""
    
    # 1. HTML form se data lena
    discharge_name = request.form.get('discharge_name')

    # 2. C program ke liye input sequence banana
    input_data = (
        "4\n"                   # Menu choice: 4 (Discharge Patient)
        f"{discharge_name}\n"   # Patient Name
        "13\n"                  # Final choice: 13 (Exit system)
    )
    
    # C program run karna
    output = run_hms_command(input_data)
    
    # Message wapas index page par bhejna
    if "discharged successfully" in output:
        msg = f"Patient '{discharge_name}' discharged and associated room freed."
    else:
        msg = f"Discharge failed or patient not found. Output:\n{output}"

    return render_template('index.html', message=msg, c_output=output)

@app.route('/free_room', methods=['POST'])
def free_room():
    """Room ko manually free karne ke liye C backend ko data bhejta hai (Menu 5)."""
    
    # 1. HTML form se data lena
    room_no = request.form.get('room_no')

    # 2. C program ke liye input sequence banana
    input_data = (
        "5\n"                   # Menu choice: 5 (Manually Free Room)
        f"{room_no}\n"          # Room Number
        "13\n"                  # Final choice: 13 (Exit system)
    )
    
    # C program run karna
    output = run_hms_command(input_data)
    
    # Message wapas index page par bhejna
    if "SUCCESS: Room" in output or "WARNING: Room" in output:
        msg = f"Room {room_no} status updated (Check System Output for details)."
    else:
        msg = f"Room Freeing failed. Check System Output below."

    return render_template('index.html', message=msg, c_output=output)


@app.route('/exit_system', methods=['POST'])
def exit_system():
    """System ko safely Exit karta hai aur data save karta hai (Menu 13)."""
    
    # C program ko sirf Exit command (13) bhejna
    input_data = "13\n"
    output = run_hms_command(input_data)
    
    if "Exiting system... Saving data..." in output:
        msg = "System safely exited, and all data records saved successfully!"
    else:
        msg = "Exit command failed. Check system output for details."

    return render_template('index.html', message=msg, c_output=output)


if __name__ == '__main__':
    print(f"Starting Flask server. Ensure '{C_EXECUTABLE}' is compiled.")
    # Flask server ko run karna
    app.run(debug=True)