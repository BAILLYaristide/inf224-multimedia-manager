import javax.swing.*;
import java.awt.*;
import java.awt.event.*;

/**
 * @class MainFrame
 * @brief Interface graphique de la télécommande multimédia.
 *
 * Cette classe crée une interface Swing permettant
 * d'interagir avec le serveur C++ via des sockets.
 *
 * L'utilisateur peut :
 * - rechercher un objet multimédia (commande print)
 * - jouer un objet multimédia (commande play)
 *
 * Les réponses du serveur sont affichées dans une zone de texte.
 */

public class MainFrame extends JFrame {

    private static final long serialVersionUID = 1L;

    private JTextArea textArea;
    private JTextField nameField;
    private RemoteClient client;

    private Action actionSearch;
    private Action actionPlay;
    private Action actionQuit;


    /**
    * Constructeur de la fenêtre principale.
    * Initialise les composants graphiques et
    * configure la communication avec le serveur.
    */
    public MainFrame() {

        super("Télécommande Multimédia - Étape 3");

        System.setProperty("apple.laf.useScreenMenuBar", "true");

        client = new RemoteClient("localhost", 3331);

        // Zone d'affichage
        textArea = new JTextArea(15, 40);
        textArea.setEditable(false);
        JScrollPane scrollPane = new JScrollPane(textArea);

        // Champ texte
        nameField = new JTextField(20);

        JPanel inputPanel = new JPanel();
        inputPanel.add(new JLabel("Nom :"));
        inputPanel.add(nameField);

        // Création des actions
        createActions();

        // Menu
        setJMenuBar(createMenuBar());

        // Toolbar
        add(createToolBar(), BorderLayout.NORTH);

        // Boutons du bas
        JPanel buttonPanel = new JPanel();
        buttonPanel.add(new JButton(actionSearch));
        buttonPanel.add(new JButton(actionPlay));
        buttonPanel.add(new JButton(actionQuit));

        // Placement
        add(inputPanel, BorderLayout.WEST);
        add(scrollPane, BorderLayout.CENTER);
        add(buttonPanel, BorderLayout.SOUTH);

        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        pack();
        setVisible(true);
    }

    /**
    * Initialise les actions associées aux boutons,
    * au menu et à la barre d'outils.
    *
    * Chaque action envoie une commande au serveur
    * et affiche la réponse dans la zone de texte.
    */
    private void createActions() {

        actionSearch = new AbstractAction("Rechercher") {
            public void actionPerformed(ActionEvent e) {
                String name = nameField.getText().trim();
                if (!name.isEmpty()) {
                    String response = client.sendCommand("print " + name);
                    textArea.append(response + "\n");
                }
            }
        };

        actionPlay = new AbstractAction("Jouer") {
            public void actionPerformed(ActionEvent e) {
                String name = nameField.getText().trim();
                if (!name.isEmpty()) {
                    String response = client.sendCommand("play " + name);
                    textArea.append(response + "\n");
                }
            }
        };

        actionQuit = new AbstractAction("Quitter") {
            public void actionPerformed(ActionEvent e) {
                System.exit(0);
            }
        };
    }


    /**
    * Crée la barre de menus contenant les commandes
    * de recherche, lecture et fermeture.
    *
    * @return la barre de menus configurée
    */
    private JMenuBar createMenuBar() {

        JMenuBar menuBar = new JMenuBar();
        JMenu menu = new JMenu("Commande");

        menu.add(new JMenuItem(actionSearch));
        menu.add(new JMenuItem(actionPlay));
        menu.addSeparator();
        menu.add(new JMenuItem(actionQuit));

        menuBar.add(menu);

        return menuBar;
    }

    /**
    * Crée la barre d'outils contenant les actions principales.
    *
    * @return la barre d'outils configurée
    */
    private JToolBar createToolBar() {

        JToolBar toolBar = new JToolBar();

        toolBar.add(actionSearch);
        toolBar.add(actionPlay);
        toolBar.addSeparator();
        toolBar.add(actionQuit);

        return toolBar;
    }

    public static void main(String[] args) {
        new MainFrame();
    }
}
