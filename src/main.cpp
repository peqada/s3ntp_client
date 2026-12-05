#include <Arduino.h>
#include <WiFi.h>

#include <esp_sntp.h>

extern const char *ssid;
extern const char *password;

// Izvada DHCP norādīto NTP serveri, ja tas jau ir pieejams.
void print_ntp_server()
{
  const ip_addr_t *server = esp_sntp_getserver(0);

  Serial0.print("NTP server: ");
  if (server != nullptr && !ip_addr_isany(server))
  {
    Serial0.println(ipaddr_ntoa(server));
  }
  else
  {
    Serial0.println("Not assigned yet");
  }
}

time_t sync_sec;
suseconds_t sync_usec;

// SNTP atzvanē tiek glabāts pēdējās veiksmīgās sinhronizācijas laiks.
void timeSyncCallback(struct timeval *tv)
{
  sync_sec = tv->tv_sec;
  sync_usec = tv->tv_usec;
}

void setup()
{
  Serial0.begin(115200);

  // Pieslēdzas Wi-Fi kā klients un gaida savienojumu.
  WiFi.mode(WIFI_STA);

  // SNTP izmantos maršrutētāja DHCP paziņoto NTP serveri.
  esp_sntp_servermode_dhcp(true);

  WiFi.begin(ssid, password);

  Serial0.print("Connecting");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial0.print(".");
  }
  Serial0.println();
  Serial0.print("IP: ");
  Serial0.println(WiFi.localIP());

  // Iestata Latvijas laika joslu, tostarp pāreju uz vasaras laiku.
  setenv("TZ", "EET-2EEST,M3.5.0/3,M10.5.0/4", 1);
  tzset();

  // Sāk SNTP sinhronizāciju un reģistrē paziņojumu par tās pabeigšanu.
  sntp_set_time_sync_notification_cb(timeSyncCallback);
  // Atkārto sinhronizāciju reizi minūtē (intervāls norādīts milisekundēs).
  sntp_set_sync_interval(60000);
  esp_sntp_init();
}

void loop()
{
  timeval tv;
  gettimeofday(&tv, nullptr);

  // Atzīme terminālī parāda, ka sistēmas pulkstenis turpina darboties.
  static time_t lastv = 0;
  if (lastv != tv.tv_sec)
  {
    lastv = tv.tv_sec;
    Serial0.write('-');
  }

  // Sinhronizācijas informāciju izvada tikai pēc jauna SNTP atjauninājuma.
  static time_t last_sync_sec = 0;
  if (last_sync_sec != sync_sec)
  {
    last_sync_sec = sync_sec;
    Serial0.printf("\nSNTP sync: %lld.%06ld\n", (long long)sync_sec, (long)sync_usec);
    print_ntp_server();
    Serial0.print(ctime(&tv.tv_sec));
    Serial0.print("IP: ");
    Serial0.println(WiFi.localIP());
  }
}