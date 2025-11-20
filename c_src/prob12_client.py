import dbus
import sys

try:
    bus = dbus.SessionBus()
    # 서버와 동일한 이름(test.noti) 및 경로(/test/noti) 사용
    obj = bus.get_object("test.noti", "/test/noti")
    iface = dbus.Interface(obj, "test.noti")
    
    msg = "Hello D-Bus!"
    print(f"[Client] 전송: {msg}")
    response = iface.Send(msg)
    print(f"[Client] 응답: {response}")

except dbus.exceptions.DBusException as e:
    print(f"에러 발생: {e}")
