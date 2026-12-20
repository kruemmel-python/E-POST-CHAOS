"""Lokaler GUI-Lebenszyklus, TLS und Moderation ohne sichtbares Fenster."""
import asyncio
from pathlib import Path
import tempfile
import tkinter as tk

import Server
from Serververwaltung import Console
from Servertest import connect, send, receive


async def run(root, folder):
    ui = Console(root, folder)
    if [len(box["values"]) for box in list(ui.fields.values())[:3]] != [100, 100, 20]:
        raise RuntimeError("Beschriftungen des Spielkerns fehlen")
    ui.flags["lan"][0].set(True)
    ui.toggle()
    if ui.task:
        raise RuntimeError("Loopback als LAN akzeptiert")
    ui.flags["lan"][0].set(False)
    for large in (False, True):
        ui.flags["acht"][0].set(large)
        ui.fields["modus"].current(79 if large else 99)
        ui.fields["arena"].current(99)
        ui.toggle()
        reader = writer = None
        try:
            async with asyncio.timeout(6):
                while not ui.room:
                    await asyncio.sleep(.03)
                    if ui.task.done():
                        ui.task.result()
            path = ui.room.args.einladung
            pin = path.read_text("ascii").split("|")[-1]
            reader, writer = await connect(Server.PORT,pin)
            send(writer, b"EPOST14-" + ui.room.code.encode())
            ticket = await receive(reader,b"P")
            ui.refresh()
            ui.table.selection_set(str(ticket[1]-48))
            peer = ui.selected()
            if not peer:
                raise RuntimeError("Eintrag fehlt")
            ui.mute()
            if not peer.muted:
                raise RuntimeError("Stummschalten fehlgeschlagen")
            ui.disconnect()
            await receive(reader,b"!")
        finally:
            if writer:
                writer.close()
                await writer.wait_closed()
            ui.toggle()
            await asyncio.gather(ui.task,return_exceptions=True)
            ui.refresh()
        if path.exists() or ui.members or ui.room:
            raise RuntimeError("Alte Sitzung noch aktiv")
    print("Serverfenster, Spielnamen, TLS-Teilnehmer, Stummschalten, Trennen, Stopp und Neustart OK")


if __name__=="__main__":
    root = tk.Tk()
    root.withdraw()
    try:
        with tempfile.TemporaryDirectory() as folder:
            asyncio.run(run(root, Path(folder)))
    finally:
        root.destroy()
