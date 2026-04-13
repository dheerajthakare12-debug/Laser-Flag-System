import asyncio
from bleak import BleakScanner, BleakClient

CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8"

async def control_flag(clients):
    while True:
        print("\n--- Current Flag Status ---")
        for i, (name, client) in enumerate(clients.items()):
            status = "Connected" if client.is_connected else "DISCONNECTED"
            print(f"[{i}] {name}: {status}")
        
        print("[A] All Flags (Sync)")
        print("[Q] Quit Program")

        choice = await asyncio.to_thread(input, "\nSelect Flag # or Command: ")
        
        if choice.lower() == 'q':
            break
        
        cmd = await asyncio.to_thread(input, "Action -> 1 (Raise) / 0 (Drop): ")
        if cmd not in ['0', '1']:
            print("Invalid Action.")
            continue

        # Option for Sync Control
        if choice.lower() == 'a':
            for name, client in clients.items():
                await client.write_gatt_char(CHARACTERISTIC_UUID, cmd.encode())
            print(f"Sent {cmd} to ALL flags.")
        
        # Option for Single Control
        else:
            try:
                idx = int(choice)
                target_name = list(clients.keys())[idx]
                target_client = clients[target_name]
                await target_client.write_gatt_char(CHARACTERISTIC_UUID, cmd.encode())
                print(f"Sent {cmd} to {target_name}")
            except (ValueError, IndexError):
                print("Invalid Selection.")

async def main():
    print("--- Initializing Flag Network ---")
    devices = await BleakScanner.discover(timeout=5.0)
    my_flags = [d for d in devices if d.name and "Optic-Flag" in d.name]

    if not my_flags:
        print("No flags found.")
        return

    clients = {}
    
    # Connect to all found flags simultaneously
    for d in my_flags:
        print(f"Connecting to {d.name}...")
        client = BleakClient(d)
        await client.connect()
        if client.is_connected:
            clients[d.name] = client

    if clients:
        try:
            await control_flag(clients)
        finally:
            print("\nShutting down connections...")
            for client in clients.values():
                await client.disconnect()
    else:
        print("Failed to establish any connections.")

if __name__ == "__main__":
    asyncio.run(main())