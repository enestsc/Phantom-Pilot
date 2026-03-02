import socket
import json
import torch
import torch.nn as nn
import torch.optim as optim

class CommanderAI(nn.Module):
    def __init__(self):
        super().__init__()
        self.net = nn.Sequential(
            nn.Linear(4, 64), nn.ReLU(),
            nn.Linear(64, 64), nn.ReLU(),
            nn.Linear(64, 2) # Uçağın gelecekteki X ve Y'sini öğrenir
        )

    def forward(self, x):
        return self.net(x)

model = CommanderAI()
optimizer = optim.Adam(model.parameters(), lr=0.003)
criterion = nn.MSELoss() 

HOST = '127.0.0.1'
PORT = 12345

print("Savaş Komutanı AI (4'lü Sürü) Başlatıldı...")

memory = []
DELAY_FRAMES = 40 

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.bind((HOST, PORT))
    s.listen()
    s.settimeout(1.0)
    
    try:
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

                            norm_x, norm_y = raw_x / 1200.0, raw_y / 800.0 # EKRANI BÜYÜTTÜK (1200x800)
                            norm_dx, norm_dy = raw_dx / 10.0, raw_dy / 10.0

                            current_state = torch.tensor([norm_x, norm_y, norm_dx, norm_dy], dtype=torch.float32)

                            # --- YAPAY ZEKA EĞİTİMİ ---
                            memory.append(current_state)
                            if len(memory) > DELAY_FRAMES:
                                old_state = memory.pop(0)
                                old_prediction = model(old_state)
                                actual_target = torch.tensor([norm_x, norm_y], dtype=torch.float32)
                                loss = criterion(old_prediction, actual_target)
                                optimizer.zero_grad()
                                loss.backward()
                                optimizer.step()

                            # --- KOMUTANIN 4 TARETE EMİRLERİ (PAC-MAN MANTIĞI) ---
                            
                            # 1. Taret (Blinky - Kırmızı): Doğrudan üstüne ateş eder
                            t1_x = raw_x
                            t1_y = raw_y
                            
                            # 2. Taret (Pinky - Pembe): Basit lineer önleme (gittiğin yönün 30 birim ilerisi)
                            t2_x = raw_x + (raw_dx * 30.0)
                            t2_y = raw_y + (raw_dy * 30.0)

                            # Yapay Zekanın uçağın kaçış rotasını tahmini
                            prediction = model(current_state)
                            ai_pred_x = prediction[0].item() * 1200.0
                            ai_pred_y = prediction[1].item() * 800.0

                            # 3. Taret (Inky - Mavi): Yapay zeka tahmininin biraz SAĞINA sıkar (Sıkıştırmak için)
                            t3_x = ai_pred_x + 80.0
                            t3_y = ai_pred_y + 80.0

                            # 4. Taret (Clyde - Turuncu): Yapay zeka tahmininin biraz SOLUNA sıkar (Sıkıştırmak için)
                            t4_x = ai_pred_x - 80.0
                            t4_y = ai_pred_y - 80.0

                            response = {
                                "t1_x": t1_x, "t1_y": t1_y,
                                "t2_x": t2_x, "t2_y": t2_y,
                                "t3_x": t3_x, "t3_y": t3_y,
                                "t4_x": t4_x, "t4_y": t4_y
                            }
                            conn.sendall((json.dumps(response)).encode('utf-8'))

                        except Exception as e: pass
            except socket.timeout: continue
    except KeyboardInterrupt: print("\nKomutan Kapatıldı!")