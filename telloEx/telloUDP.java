import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.SocketTimeoutException;

public class telloUDP {

    private DatagramSocket socket;
    private InetAddress telloAddress;

    public telloUDP() {
        try {
            socket = new DatagramSocket();
            // FIX: Set a timeout so the GUI doesn't freeze if Tello doesn't reply
            socket.setSoTimeout(500); 
            
            telloAddress = InetAddress.getByName(telloParam.TELLO_IP);
            
            // Note: This might fail if WiFi isn't connected yet, but it's non-blocking now
            sendCommand(telloParam.SDK_MODE);
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public void sendCommand(String cmd) {
        try {
            byte[] buffer = cmd.getBytes();
            DatagramPacket packet =
                    new DatagramPacket(buffer, buffer.length,
                            telloAddress, telloParam.TELLO_PORT);
            socket.send(packet);
            System.out.println("Sent: " + cmd);
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public String getBattery() {
        // Send request
        sendCommand(telloParam.BATTERY);
        
        try {
            byte[] buffer = new byte[1024];
            DatagramPacket response = new DatagramPacket(buffer, buffer.length);
            
            // This will now wait max 0.5 seconds, then throw exception if no reply
            socket.receive(response);
            
            String result = new String(response.getData(), 0, response.getLength()).trim();
            return result;
            
        } catch (SocketTimeoutException se) {
            // Expected behavior if Tello is off or busy
            return "N/A"; 
        } catch (Exception e) {
            e.printStackTrace();
            return "Err";
        }
    }
}