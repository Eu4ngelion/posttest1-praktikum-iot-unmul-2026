# Posttest 1 Praktikum Internet of Things A: Monitoring dan Kontrol Level Gas Berbasis ESP32-C3 Mini dan Sensor MQ-2 Menggunakan Platform Blynk

##  Deskripsi
<div align="justify">
Posttest ini membahas pembuatan sistem Internet of Things (IoT) untuk monitoring dan kontrol level gas menggunakan board ESP32-C3 Mini dan sensor MQ-2 yang terhubung dengan platform Blynk melalui jaringan Wi-Fi. Sistem ini mampu membaca nilai kadar gas secara real-time dari sensor, kemudian menampilkan dan merespons nilai tersebut melalui tiga LED sebagai indikator. LED hijau (LED1) akan berkedip selama 3 detik ketika level gas berada pada rentang 0–200, LED kuning (LED2) akan berkedip selama 5 detik saat berada pada rentang 201–500, dan LED merah (LED3) akan berkedip selama 7 detik ketika nilai gas melebihi 500. Dengan perbedaan warna dan durasi kedipan ini, pengguna dapat dengan mudah mengenali tingkat bahaya gas di lingkungan.
</div>
</br>
<div align="justify">
Selain itu, sistem juga menyediakan dua mode kontrol, yaitu mode sensor dan mode manual. Pada mode sensor, pembacaan gas dilakukan langsung dari sensor MQ-2, sedangkan pada mode manual, nilai gas dapat diinput melalui platform Blynk untuk mensimulasikan kondisi tertentu. Jika nilai gas diatur ke 0, maka LED dapat dikontrol secara langsung (nyala atau mati) melalui switch di Blynk tanpa efek berkedip. Namun, jika nilai yang dimasukkan sesuai dengan rentang yang telah ditentukan, maka LED akan berkedip secara otomatis mengikuti aturan yang berlaku. Proses pembaruan kondisi LED dilakukan secara berulang dengan jeda sekitar 2 detik, sehingga sistem tetap responsif terhadap perubahan nilai gas baik dari sensor maupun input manual.
</div>

##  Daftar Isi

- [Daftar Isi](#daftar-isi)
- [Deskripsi](#deskripsi)
- [Komponen yang Digunakan](#komponen-yang-digunakan)
- [Board Schematic](#board-schematic)
- [Anggota Kelompok](#anggota-kelompok)

---

## Komponen yang Digunakan

- **Breadboard**
- **Kabel Jumper dan Kabel USB Type-C**
- **ESP32-C3 Mini** (Sebagai perangkat microcontroller)
- **Sensor MQ2** (Sebagai sensor gas)
- **3 Buah LED (hijau, kuning, merah)** (Sebagai aktuator)
- **Platform Blynk (website)** (sebagai platform IoT)

---

## Board Schematic 

![Board Schematic](schematic.jpeg)

### Penjelasan  
Rangkaian menggunakan ESP32-C3 Mini sebagai pengendali utama yang terhubung dengan tiga LED dan satu sensor MQ-2. Setiap LED berfungsi sebagai indikator level gas dengan warna dan pin yang berbeda. Sensor MQ-2 digunakan untuk mendeteksi kadar gas di lingkungan dan mengirimkan data ke ESP32-C3 Mini.

### Konfigurasi Pin  

| Komponen       | Keterangan               | Pin ESP32 |
|----------------|--------------------------|-----------|
| LED1 (Hijau)   | Indikator gas rendah     | GPIO 5    |
| LED2 (Kuning)  | Indikator gas sedang     | GPIO 7    |
| LED3 (Merah)   | Indikator gas tinggi     | GPIO 8    |
| LED (Semua)    | Ground (katoda)          | GND       |
| MQ-2 (Signal)  | Output pembacaan gas     | GPIO 1    |
| MQ-2 (VCC)     | Daya sumber tegangan     | 5V        |
| MQ-2 (GND)     | Ground                   | GND       |

---

##  Anggota Kelompok

- **Muhammad Arya Fayyadh Razan** - 2309106010 - *Platform Blynk* 
- **Ahmad Zuhair Nur Aiman** - 2309106025 - *Perakitan rangkaian*
- **Injil Karepowan** - 2309106028 - *Pemrograman ESP32 (coding)*
- **Annisa Rosaliyanti** - 2309106127 - *Perakitan rangkaian*
