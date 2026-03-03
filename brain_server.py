import socket
import json
import torch
import torch.nn as nn
import torch.optim as optim
import matplotlib.pyplot as plt
from collections import deque

# --- YENİ NESİL LSTM (ZAMAN SERİSİ) YAPAY ZEKA ---
class CommanderAI(nn.Module):
    def __init__(self):
        super().__init__()
        # LSTM Katmanı: Son 10 hareketi hafızasında tutup kavisleri (eğrileri) anlar
        self.lstm = nn.LSTM(input_size=4, hidden_size=64, num_layers=1, batch_first=True)
        # Çıkarım Katmanı: LSTM'den gelen kavis bilgisini X ve Y koordinatına çevirir
        self.fc = nn.Sequential(
            nn.Linear(64, 32), nn.ReLU(),
            nn.Linear(32, 2)
        )

    def forward(self, x):
        # x'in boyutu: (Batch=1, Zaman_Adımı=10, Özellik=4)
        lstm_out, _ = self.lstm(x)
        # Sadece en son zaman adımının (t=10) çıktısını alıyoruz
        last_out = lstm_out[:, -1, :]
        return self.fc(last_out)

model = CommanderAI()
# LSTM'ler daha karmaşık olduğu için öğrenme hızını biraz düşürdük (Daha dengeli öğrensin)
optimizer = optim.Adam(model.parameters(), lr=0.001)
criterion = nn.MSELoss() 

HOST = '127.0.0.1'
PORT = 12345

print("Savaş Komutanı AI (LSTM Yörünge Modeli) Başlatıldı...")

# --- GRAFİK ALTYAPISI ---
plt.ion()
fig, ax = plt.subplots()
ax.set_title("LSTM Yapay Zeka Sapma Analizi")
ax.set_xlabel("Son Güncellemeler")
ax.set_ylabel("Sapma (Piksel)")
ax.set_ylim(0, 150)

error_history = deque(maxlen=50)
line, = ax.plot([], [], color='red', marker='o', markersize=4)

# --- ZAMAN SERİSİ VE HAFIZA AYARLARI ---
SEQ_LENGTH = 10 # Model karar vermek için son 10 kareyi "video" gibi izler
DELAY_FRAMES = 30 # Gelecekteki 30. kareyi tahmin etmeye çalışır

input_sequence = deque(maxlen=SEQ_LENGTH)
memory = []

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.bind((HOST, PORT))
    s.listen()
    s.settimeout(1.0)
    
    try:
        frame_count = 0
        while True:
            try:
                conn, addr = s.accept()
                with conn:
                    data = conn.recv(1024)
                    if data:
                        try:
                            packet = json.loads(data.decode('utf-8'))
                            raw_x, raw_y = packet['target_x'], packet['target_y']
                            raw_dx, raw_dy = packet['target_dx'], packet['target_dy']

                            norm_x, norm_y = raw_x / 1200.0, raw_y / 800.0
                            norm_dx, norm_dy = raw_dx / 10.0, raw_dy / 10.0

                            # 1. Adım: O anki durumu sıraya ekle
                            current_state = [norm_x, norm_y, norm_dx, norm_dy]
                            input_sequence.append(current_state)

                            # Eğrileri anlamak için elimizde en az 10 karelik bir geçmiş birikmesini bekle
                            if len(input_sequence) == SEQ_LENGTH:
                                # Boyutu LSTM'e uygun hale getir: (1, 10, 4)
                                seq_tensor = torch.tensor([list(input_sequence)], dtype=torch.float32)

                                # --- YAPAY ZEKA EĞİTİMİ ---
                                memory.append(seq_tensor)
                                if len(memory) > DELAY_FRAMES:
                                    old_seq = memory.pop(0)
                                    old_prediction = model(old_seq)
                                    actual_target = torch.tensor([[norm_x, norm_y]], dtype=torch.float32)
                                    
                                    loss = criterion(old_prediction, actual_target)
                                    optimizer.zero_grad()
                                    loss.backward()
                                    optimizer.step()

                                    # --- CANLI GRAFİK GÜNCELLEMESİ ---
                                    try: frame_count += 1
                                    except NameError: frame_count = 1
                                    
                                    if frame_count % 5 == 0:
                                        pred_x_pixel = old_prediction[0][0].item() * 1200.0
                                        pred_y_pixel = old_prediction[0][1].item() * 800.0
                                        act_x_pixel = norm_x * 1200.0
                                        act_y_pixel = norm_y * 800.0
                                        
                                        pixel_error = ((pred_x_pixel - act_x_pixel)**2 + (pred_y_pixel - act_y_pixel)**2)**0.5
                                        error_history.append(pixel_error)
                                        
                                        line.set_xdata(range(len(error_history)))
                                        line.set_ydata(error_history)
                                        ax.set_xlim(0, max(10, len(error_history)))
                                        plt.pause(0.001)

                                # --- TARET EMİRLERİ VE KISKAÇ ---
                                prediction = model(seq_tensor)
                                ai_pred_x = prediction[0][0].item() * 1200.0
                                ai_pred_y = prediction[0][1].item() * 800.0

                                t1_x = raw_x
                                t1_y = raw_y
                                t2_x = raw_x + (raw_dx * 30.0)
                                t2_y = raw_y + (raw_dy * 30.0)
                                
                                # Kıskaç Hareketleri (AI'nin hedefinin sağ ve solu)
                                t3_x = ai_pred_x + 80.0
                                t3_y = ai_pred_y + 80.0
                                t4_x = ai_pred_x - 80.0
                                t4_y = ai_pred_y - 80.0

                                response = {
                                    "t1_x": t1_x, "t1_y": t1_y,
                                    "t2_x": t2_x, "t2_y": t2_y,
                                    "t3_x": t3_x, "t3_y": t3_y,
                                    "t4_x": t4_x, "t4_y": t4_y
                                }
                                conn.sendall((json.dumps(response)).encode('utf-8'))
                            else:
                                # Hafıza dolana kadar (ilk yarım saniye) taretler merkeze baksın
                                pass 

                        except Exception as e: pass
            except socket.timeout: 
                plt.pause(0.001)
                continue
    except KeyboardInterrupt: 
        print("\nKomutan Kapatıldı!")
        plt.ioff()
        plt.show()