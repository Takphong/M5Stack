import java.awt.*;
import javax.swing.*;

public class telloGUI extends JFrame {

    private telloUDP tello = new telloUDP();
    private JTextField txtIP;
    private JTextField txtPort;
    private JLabel lblBattery;

    public telloGUI() {
        initComponents();
        startBatteryMonitor();
    }

    private void initComponents() {
        // Window Setup
        setTitle("Tello communication");
        setSize(450, 450); // Increased height slightly
        setDefaultCloseOperation(EXIT_ON_CLOSE);
        getContentPane().setBackground(new Color(60, 60, 60));
        setLayout(new GridBagLayout());
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(10, 15, 5, 15);
        gbc.fill = GridBagConstraints.HORIZONTAL;

        // Fonts
        Font labelFont = new Font("SansSerif", Font.BOLD, 18);
        Font btnFont = new Font("SansSerif", Font.PLAIN, 14);

        // --- Left Column: Inputs ---
        gbc.gridx = 0;
        gbc.gridy = 0;
        JLabel lblIP = new JLabel("Please insert IP");
        lblIP.setForeground(Color.WHITE);
        lblIP.setFont(labelFont);
        add(lblIP, gbc);

        gbc.gridy = 1;
        txtIP = new JTextField("192.168.10.1", 10);
        add(txtIP, gbc);

        gbc.gridy = 2;
        JLabel lblPort = new JLabel("Please insert port");
        lblPort.setForeground(Color.WHITE);
        lblPort.setFont(labelFont);
        add(lblPort, gbc);

        gbc.gridy = 3;
        txtPort = new JTextField("8889", 10);
        add(txtPort, gbc);

        // --- Right Column: Battery ---
        gbc.gridx = 1;
        gbc.gridy = 0;
        gbc.gridheight = 2;
        lblBattery = new JLabel("Battery --%", SwingConstants.CENTER);
        lblBattery.setOpaque(true);
        lblBattery.setBackground(Color.BLUE);
        lblBattery.setForeground(Color.WHITE);
        lblBattery.setFont(new Font("SansSerif", Font.PLAIN, 16));
        lblBattery.setPreferredSize(new Dimension(120, 60));
        add(lblBattery, gbc);

        // --- Bottom: Buttons ---
        gbc.gridx = 0;
        gbc.gridheight = 1;
        gbc.weightx = 0;
        
        // FIX: Added "Forward" here so the button is created
        String[] btnLabels = {"Connect", "Takeoff", "Landing", "Forward", "Close"};
        
        for (int i = 0; i < btnLabels.length; i++) {
            gbc.gridy = 4 + i;
            JButton btn = new JButton(btnLabels[i]);
            btn.setFont(btnFont);
            btn.setPreferredSize(new Dimension(150, 30));
            
            final String label = btnLabels[i];
            btn.addActionListener(e -> handleButtonClick(label));
            
            add(btn, gbc);
        }
    }

    private void handleButtonClick(String label) {
        System.out.println("Button Clicked: " + label); // Debug log
        switch (label) {
            case "Connect": 
                // TelloUDP connects in constructor automatically
                // You could add manual re-connect logic here if desired
                tello.sendCommand(telloParam.SDK_MODE);
                break;
            case "Takeoff": tello.sendCommand(telloParam.TAKEOFF); break;
            case "Landing": tello.sendCommand(telloParam.LAND); break;
            case "Forward": tello.sendCommand(telloParam.forward(50)); break;
            case "Close": System.exit(0); break;
        }
    }

    private void startBatteryMonitor() {
        // Run every 3 seconds
        new Timer(3000, e -> {
            // This is now safe because getBattery() has a timeout
            String battery = tello.getBattery();
            lblBattery.setText("Battery " + battery + "%");
        }).start();
    }

    public static void main(String[] args) {
        try { UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName()); } 
        catch (Exception e) {}
        
        EventQueue.invokeLater(() -> new telloGUI().setVisible(true));
    }
}