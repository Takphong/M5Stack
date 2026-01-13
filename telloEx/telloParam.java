public class telloParam {
    
    // Network
    public static final String TELLO_IP = "192.168.10.1";
    public static final int TELLO_PORT = 8889;

    // Basic commands
    public static final String SDK_MODE = "command";
    public static final String TAKEOFF = "takeoff";
    public static final String LAND = "land";
    public static final String BATTERY = "battery?";

    // Movement (cm)
    public static String forward(int cm) {
        return "forward " + cm;
    }

    public static String left(int cm) {
        return "left " + cm;
    }
    
    public static String right(int cm) {
        return "right " + cm;
    }
}
