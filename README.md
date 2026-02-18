# 🖼️ Image Steganography Using LSB Method in C

## 📌 About the Project

This project implements **Image Steganography** using the C programming language.
Steganography is a technique used to hide secret information inside another file without revealing its existence.

In this project, secret text data is embedded inside a BMP image file and can later be extracted back using a decoding process.

The main objective of this project is to understand data hiding techniques, file handling, and bit-level manipulation.

---

## 🔐 What is Steganography?

Steganography is the process of concealing secret data within a carrier file such as an image, audio, or video.

Unlike encryption, which hides the content of data, steganography hides the presence of data itself.

---

## ⚙️ Method Used — LSB (Least Significant Bit)

This project uses the **Least Significant Bit (LSB) encoding technique**.

In LSB encoding:

* Secret data is converted into binary.
* Bits of secret data are embedded into the least significant bits of image pixels.
* Changes made to pixels are visually undetectable.

This makes it an effective method for hiding information inside images.

---

## 🖼️ Why BMP Image Format?

BMP images are used because they are **uncompressed image files**.

Advantages of BMP:

* No compression loss
* Direct pixel access
* Predictable file structure
* Suitable for bit manipulation

Compressed formats like JPG or PNG may distort hidden data.

---

## 🔑 Magic String Authentication

A **magic string** is embedded into the image during encoding as a signature.

During decoding, the user must enter the same magic string to extract the hidden data.

Purpose:

* Verifies encoded image authenticity
* Prevents decoding of random images
* Acts like a security key

---

## 🚀 Features

* Encode secret text into BMP image
* Decode hidden text from stego image
* Magic string verification
* File size validation
* Image capacity checking
* Secure LSB data embedding

---

## ▶️ How It Works

### Encoding Process

1. Open source BMP image.
2. Open secret text file.
3. Check image capacity.
4. Copy image header.
5. Embed magic string signature.
6. Encode file extension and size.
7. Encode secret data using LSB.
8. Generate output stego image.

---

### Decoding Process

1. Open stego image.
2. Verify magic string.
3. Extract file extension.
4. Decode secret file size.
5. Retrieve hidden data.
6. Generate output text file.

---

## 🛠️ Technologies Used

* C Programming
* File Handling
* Bit Manipulation
* LSB Encoding Technique
* BMP Image Processing

---

## 📂 Project Structure

```
Steganography/
│
├── encode.c
├── decode.c
├── common.h
├── beautiful.bmp
├── secret.txt
├── output.bmp
├── README.md
```

## ▶️ How to Compile & Run

### Compile

```
gcc *.c
```

### Encoding

```
./a.out -e beautiful.bmp secret.txt output.bmp
```

### Decoding

```
./a.out -d output.bmp decoded.txt
```

## 🖥️ Sample Execution

### Encoding

```
Selected Encoding !!!
INFO: Encoding Procedure Started
INFO: Checking image capacity
INFO: Encoding secret data
INFO: Encoding Done Successfully
```

---

### Decoding

```
Selected Decoding !!!
Enter magic string : #*
INFO: Decoding Done Successfully
```

---

## 🎯 Applications

* Secure data transmission
* Digital watermarking
* Copyright protection
* Confidential communication
* Cybersecurity learning

---

## 📚 Learning Outcomes

* Image file structure understanding
* Bit-level data manipulation
* LSB encoding and decoding
* File handling in C
* Data hiding techniques

---

## 👨‍💻 Author

**Roshan Jameer**
GitHub: https://github.com/Roshan12072000

---

## 📜 Note

This project was developed for educational purposes to understand steganography and low-level data encoding concepts.
