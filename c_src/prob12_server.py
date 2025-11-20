import dbus
import dbus.service
from dbus.mainloop.glib import DBusGMainLoop
from gi.repository import GLib

class NotiServer(dbus.service.Object):
    def __init__(self):
        # 이름: test.noti
        bus_name = dbus.service.BusName("test.noti", bus=dbus.SessionBus())
        dbus.service.Object.__init__(self, bus_name, "/test/noti")

    @dbus.service.method("test.noti", in_signature='s', out_signature='s')
    def Send(self, message):
        print(f"\n[Server] 받은 메시지: {message}")
        return "서버 수신 완료!"

DBusGMainLoop(set_as_default=True)
server = NotiServer()
print("=== [Server] 실행 중 (Ctrl+C로 종료) ===")
loop = GLib.MainLoop()
loop.run()
