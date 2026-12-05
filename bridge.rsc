# dec/05/2026 15:29:11 by RouterOS 6.49.23

/interface bridge
add name=bridge1
/interface wireless
set [ find default-name=wlan1 ] band=2ghz-onlyn country=latvia disabled=no \
    frequency=auto mode=ap-bridge ssid=MansSSID-XX # XX - darba vietas numurs
/interface wireless security-profiles
set [ find default=yes ] authentication-types=wpa2-psk mode=dynamic-keys \
    supplicant-identity=MikroTik wpa2-pre-shared-key=*** # nomaini ar labu paroli
/ip pool
add name=dhcp_pool0 ranges=192.168.XX.100-192.168.XX.200
/ip dhcp-server
add address-pool=dhcp_pool0 disabled=no interface=bridge1 name=dhcp1
/interface bridge port
add bridge=bridge1 interface=ether2
add bridge=bridge1 interface=wlan1
/ip address
add address=192.168.XX.254/24 interface=bridge1 network=192.168.XX.0
/ip cloud
set update-time=no
/ip dhcp-server lease
add address=192.168.XX.2 mac-address=AA:BB:CC:DD:EE:FF server=dhcp1
# Klases AP ir 192.168.200.1
/ip dhcp-server network
add address=192.168.XX.0/24 dns-server=192.168.200.1 gateway=192.168.XX.1 \
    ntp-server=192.168.200.1
/ip dns
set servers=192.168.200.1
/ip route
add distance=1 gateway=192.168.XX.1
/system clock
set time-zone-name=Europe/Riga
/system ntp client
set enabled=yes primary-ntp=192.168.200.1
