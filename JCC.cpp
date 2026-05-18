package oracle;
import java.sql.*;
import java.util.Scanner;

public class practical3 {
    public static void main(String[] args) throws Exception {

        // Load driver
        Class.forName("oracle.jdbc.driver.OracleDriver");

        // Connect DB
        Connection con = DriverManager.getConnection(
                "jdbc:oracle:thin:@localhost:1521:xe",
                "system",
                "root"
        );

        System.out.println("Connected");

        // Input
        Scanner sc = new Scanner(System.in);

        System.out.print("Enter id: ");
        int id = sc.nextInt();
        sc.nextLine();

        System.out.print("Enter name: ");
        String name = sc.nextLine();

        System.out.print("Enter college: ");
        String college = sc.nextLine();

        System.out.print("Enter email: ");
        String email = sc.nextLine();

        // Insert query
        PreparedStatement ps = con.prepareStatement(
                "INSERT INTO student(id, name, college, email) VALUES (?, ?, ?, ?)"
        );

        ps.setInt(1, id);
        ps.setString(2, name);
        ps.setString(3, college);
        ps.setString(4, email);

        int rows = ps.executeUpdate();
        System.out.println(rows + " row inserted");

        // Display data
        Statement st = con.createStatement();
        ResultSet rs = st.executeQuery("SELECT * FROM student");

        System.out.println("\nStudent Table:");
        while (rs.next()) {
            System.out.println(rs.getInt(1) + " " +
                               rs.getString(2) + " " +
                               rs.getString(3) + " " +
                               rs.getString(4));
        }

        // Close
        sc.close();
        con.close();
    }
}
