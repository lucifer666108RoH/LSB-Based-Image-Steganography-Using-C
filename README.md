IMAGE_STEGANOGRAPHY

A command-line application that securely hides secret text inside digital images using steganography techniques. It enables confidential data transmission while preserving the original image quality.

🖼️ Image Steganography Application in C
A terminal-based Image Steganography application developed using the C programming language. This project demonstrates secure data hiding by embedding secret messages into image files using the Least Significant Bit (LSB) technique.

It focuses on low-level data manipulation, file handling, and information security concepts commonly used in embedded and system-level applications.

🔧 Features
➕ Encode Message – Hide secret text inside an image
🔓 Decode Message – Extract hidden text from the encoded image
🖼️ Image Quality Preservation – No visible distortion after encoding
📂 File-Based Operation – Works directly with image files
🖥️ CLI Interface – Simple and user-friendly terminal interaction

💡 Key Highlights
🔐 Secure Data Hiding – Uses LSB manipulation technique
🧮 Bitwise Operations – Demonstrates binary-level data handling
🛑 Input Validation – Prevents invalid operations and file errors
🧱 Modular Codebase – Organized into reusable functions
🧠 Memory-Safe Implementation – Proper use of pointers and dynamic memory


📁 Project Structure

.
├── main.c              # Program entry and menu handling
├── encode.c            # Encoding logic for hiding data
├── decode.c            # Decoding logic for extracting data
├── steganography.h     # Function declarations and macros
├── input_image.bmp    # Sample image for encoding
├── output_image.bmp   # Encoded image with hidden data
└── README.md           # Project documentation


🧠 Core Concepts Used
📂 File Handling in C (fopen, fread, fwrite)
🧮 Bitwise Operations
🧾 Structures and Pointers
🧠 Dynamic Memory Allocation
🧩 Modular Programming
🖥️ Menu-Driven CLI Design
🔐 Basics of Information Security


✅ How to Compile & Run

gcc main.c encode.c decode.c -o steganography
./steganography

👨‍💻 Author
Anudeeep R
Embedded Systems & C Developer

🏷️ Tags
#CProgramming #Steganography #ImageProcessing
#EmbeddedC #FileHandlingInC #BitwiseOperations
#SystemProgramming #InformationSecurity #TechPortfolio
